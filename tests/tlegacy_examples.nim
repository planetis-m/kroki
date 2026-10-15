# The examples in this file mirror the code blocks in ../README.md by hand;
# keep the type definitions and operations identical. README.md says the same
# at the top, so the two never drift silently.
import std/[assertions, result]
import kroki
import exception_adapter

template check(cond: bool; msg = "") =
  if not cond: raiseAssert(msg)

type
  Person = object
    name: string
    age: int
    active: bool

  Event = object
    id: int
    name: string

  Tool = object
    name: string
    schema: RawJson

  ContentKind = enum
    text, parts

  Content = object
    case kind: ContentKind
    of text:
      body: string
    of parts:
      items: seq[string]

  Page = object
    number: int
    status: string

  ResponseStatus = enum
    completed, inProgress = "in_progress", unknown

proc readJson(dst: var Content; p: var JsonParser; unknownFields: UnknownFieldPolicy) {.raises: JsonException, noinline.} =
  case p.kind
  of jkString:
    dst = Content(kind: text)
    readJson(dst.body, p, unknownFields)
  of jkArray:
    dst = Content(kind: parts)
    readJson(dst.items, p, unknownFields)
  else:
    p.parseError()

proc writeJson(w: var JsonWriter; value: Content) {.raises: JsonException, noinline.} =
  case value.kind
  of text:
    writeJson(w, value.body)
  of parts:
    writeJson(w, value.items)

proc readJson(dst: var Page; p: var JsonParser; unknownFields: UnknownFieldPolicy) {.raises: JsonException, noinline.} =
  for field in p.jsonFields:
    if field == "number":
      readJson(dst.number, p, unknownFields)
    elif field == "status":
      readJson(dst.status, p, unknownFields)
    elif unknownFields == ufReject:
      p.parseError(jeUnknownField)
    else:
      p.skipJson()

proc readJson(dst: var ResponseStatus; p: var JsonParser;
              unknownFields: UnknownFieldPolicy) {.raises: JsonException, noinline.} =
  readJson(dst, p, unknownFields, unknown)

proc quickStart() =
  case checkedFromJson("""{"name":"Ada","age":37,"active":true}""", Person)
  of Ok(person):
    check person.name == "Ada"
    check person.age == 37
    check person.active
    check checkedToJson(person).get("") == """{"name":"Ada","age":37,"active":true}"""
  of Err(e):
    check false, $e

proc unknownFields() =
  let payload = """{"name":"Ada","age":37,"active":true,"extra":1}"""
  let compatible = checkedFromJson(payload, Person)
  let exact = checkedFromJson(payload, Person, unknownFields = ufReject)
  check compatible.isOk
  check exact.isErr

proc jsonLinesExample() =
  var ids: seq[int] = @[]
  var names: seq[string] = @[]
  for line in checkedJsonLines[Event]("{\"id\":1,\"name\":\"opened\"}\n{\"id\":2,\"name\":\"closed\"}\n"):
    case line
    of Ok(event):
      ids.add event.id
      names.add event.name
    of Err(e):
      check false, $e
  check ids == @[1, 2]
  check names == @["opened", "closed"]

proc rawJsonExample() =
  let tool = checkedFromJson(
    """{"name":"search","schema": { "type": "object" }}""", Tool).get(Tool())
  check $tool.schema == "{ \"type\": \"object\" }"
  check checkedToJson(tool).get("") == """{"name":"search","schema":{ "type": "object" }}"""

proc customShapes() =
  let content = checkedFromJson("[\"first\",\"second\"]", Content).get(Content())
  check checkedToJson(content).get("") == "[\"first\",\"second\"]"

proc customObjectReader() =
  let page = checkedFromJson("{\"number\":4,\"status\":\"ok\"}", Page).get(Page())
  check page.number == 4
  check page.status == "ok"

proc enumFallback() =
  check checkedFromJson("\"in_progress\"", ResponseStatus).get(completed) == inProgress
  check checkedFromJson("\"delayed\"", ResponseStatus).get(completed) == unknown

proc main() =
  quickStart()
  unknownFields()
  jsonLinesExample()
  rawJsonExample()
  customShapes()
  customObjectReader()
  enumFallback()

main()
