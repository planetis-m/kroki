# Shared scaffolding for the topic test files: the `check` template, the
# decode/encode helpers, and the fixtures (types plus their custom readers and
# writers) that more than one file uses.
import std/[assertions, options, result]
import kroki
import exception_adapter

template check*(cond: bool; msg = "") =
  # Unlike `assert`, never compiled out.
  if not cond: raiseAssert(msg & " " & astToStr(cond))

proc decoded*[T](input: string; typ: typedesc[T];
                unknownFields = ufSkip): T {.untyped.} =
  # `case` on a Result does not compile in an untyped generic yet.
  let decoded = checkedFromJson(input, T, unknownFields)
  if decoded.isErr: raiseAssert($decoded.error(JsonError()))
  result = decoded.get(default(T))

proc errorOf*[T](input: string; typ: typedesc[T];
                unknownFields = ufSkip): string {.untyped.} =
  let decoded = checkedFromJson(input, T, unknownFields)
  result = if decoded.isErr: $decoded.error(JsonError()) else: ""

proc rejects*[T](input: string; typ: typedesc[T];
                unknownFields = ufSkip): bool {.untyped.} =
  checkedFromJson(input, T, unknownFields).isErr

proc encoded*[T](value: T): string {.untyped.} =
  let output = checkedToJson(value)
  if output.isErr: raiseAssert($output.error(JsonError()))
  result = output.get("")

proc writeErrorOf*[T](value: T): string {.untyped.} =
  let output = checkedToJson(value)
  result = if output.isErr: $output.error(JsonError()) else: ""

proc writeFails*[T](value: T): bool {.untyped.} =
  checkedToJson(value).isErr

type
  Colour* = enum
    red, blue
  Child* = object
    value*: int
  Sample* = object
    name*: string
    count*: int64
    enabled*: bool
    colour*: Colour
    child*: Option[Child]
    values*: seq[int]
  ContentKind* = enum
    text, parts
  Content* = object
    case kind*: ContentKind
    of text: body*: string
    of parts: items*: seq[string]
  Page* = object
    number*: int
    status*: string
  OpenObject* = object
    fields*: seq[(string, int)]
  ResponseStatus* = enum
    completed, inProgress = "in_progress", failed, cancelled, queued, incomplete, unknown
  WireStatus* = enum
    ready = "wire_ready", stopped
  FailingWrite* = object
  NamedTuple* = tuple[name: string, count: int]
  Triple* = (int, string, bool)
  Three* = array[3, int]
  Empty* = array[0, int]
  Holey* = enum
    first = 1, last = (5, "final")
  Node* = ref object
    value*: int
    next*: nil Node
  Linked* = object
    head*: nil Node
    colours*: set[Colour]

proc readJson*(dst: var Page; p: var JsonParser;
               unknownFields: UnknownFieldPolicy) {.raises: JsonErrorCode, noinline.} =
  for field in p.jsonFields:
    if field == "number":
      readJson(dst.number, p, unknownFields)
    elif "status" == field:
      readJson(dst.status, p, unknownFields)
    elif unknownFields == ufReject:
      p.parseError(jeUnknownField)
    else:
      p.skipJson()

proc readJson*(dst: var OpenObject; p: var JsonParser;
               unknownFields: UnknownFieldPolicy) {.raises: JsonErrorCode, noinline.} =
  for field in p.jsonFields:
    var value = 0
    readJson(value, p, unknownFields)
    dst.fields.add ($field, value)

proc readJson*(dst: var ResponseStatus; p: var JsonParser;
               unknownFields: UnknownFieldPolicy) {.raises: JsonErrorCode, noinline.} =
  readJson(dst, p, unknownFields, unknown)

proc readJson*(dst: var Content; p: var JsonParser;
               unknownFields: UnknownFieldPolicy) {.raises: JsonErrorCode, noinline.} =
  case p.kind
  of jkString:
    dst = Content(kind: text, body: "")
    readJson(dst.body, p, unknownFields)
  of jkArray:
    dst = Content(kind: parts, items: @[])
    readJson(dst.items, p, unknownFields)
  else:
    p.parseError()

proc writeJson*(w: var JsonWriter; value: Content) {.raises: JsonErrorCode, noinline.} =
  case value.kind
  of text: writeJson(w, value.body)
  of parts: writeJson(w, value.items)

proc writeJson*(w: var JsonWriter; value: Page) {.raises: JsonErrorCode, noinline.} =
  w.write "{\"number\":"
  writeJson(w, value.number)
  w.write ",\"status\":"
  writeJson(w, value.status)
  w.write "}"

proc writeJson*(w: var JsonWriter; value: FailingWrite) {.raises: JsonErrorCode, noinline.} =
  w.write "allocated writer storage"
  w.writeError()

proc sameSample*(a, b: Sample): bool =
  result = a.name == b.name and a.count == b.count and a.enabled == b.enabled and
    a.colour == b.colour and a.child.isSome == b.child.isSome and a.values == b.values
  if result and a.child.isSome:
    result = a.child.unsafeGet.value == b.child.unsafeGet.value

proc samePage*(a: Page; number: int; status: string): bool =
  a.number == number and a.status == status
