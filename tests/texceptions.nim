# Native exception API tests, independent of the Result migration adapter.
import std/[assertions, strutils]
import kroki

template check(cond: bool; msg: string) =
  if not cond: raiseAssert(msg)

type
  Custom = object
    value: int
  Failing = object

var cleanups {.threadvar.}: int
var reachedAfterError {.threadvar.}: int

proc readJson(dst: var Custom; p: var JsonParser;
              policy: UnknownFieldPolicy) {.raises: JsonException, noinline.} =
  defer: inc cleanups
  readJson(dst.value, p, policy)

proc writeJson(w: var JsonWriter; v: Failing) {.raises: JsonException, noinline.} =
  w.write "allocated writer storage"
  w.writeError()
  inc reachedAfterError

proc parent(input: string): Custom {.raises: JsonException, noinline.} =
  result = fromJson(input, Custom)

proc main() =
  try:
    let x = parent("42")
    check x.value == 42, "line 32"
  except:
    check false, "line 34"
  check cleanups == 1, "line 35"
  try:
    discard parent("x")
    check false, "line 38"
  except JsonException as e:
    let detail = JsonError(kind: e.code, pos: e.pos)
    check detail.kind == jeDigitExpected and detail.pos == 0, "line 41"
    check $detail == "JSON at byte 0: expected digit", "line 42"
    check e.msg == $detail, "line 43"
    # A saved diagnostic survives a nested parse failure in this handler.
    try: discard fromJson("[1,]", seq[int])
    except: discard
    check detail.kind == jeDigitExpected and detail.pos == 0, "line 47"
  except:
    check false, "line 49"
  check cleanups == 2, "line 50"
  try:
    discard toJson(Failing())
    check false, "line 53"
  except JsonException as e:
    let detail = JsonError(kind: e.code, pos: e.pos)
    check detail.kind == jeInvalid and detail.pos == 24, "line 56"
  except:
    check false, "line 58"
  check reachedAfterError == 0, "line 59"
  var values: seq[int] = @[]
  var failures: seq[int] = @[]
  let handler = proc(e: JsonException) {.closure.} =
    let detail = JsonError(kind: e.code, pos: e.pos)
    failures.add detail.pos
    values.add -1
  for value in jsonLines[int]("1\n\n2 \r\nx\n3", handler):
    values.add value
  check values == @[1, 2, -1, 3], "line 68"
  check failures == @[7], "line 69"
  # JSONL must not catch exceptions raised in the consumer's loop body.
  var errors = 0
  let noErrors = proc(e: JsonException) {.closure.} = inc errors
  try:
    for value in jsonLines[int]("1\n2", noErrors):
      discard fromJson("x", int)
  except: discard
  check errors == 0, "line 77"

main()
