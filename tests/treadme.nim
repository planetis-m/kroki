# Mirrors README.md; original example assertions live in tlegacy_examples.
import std/assertions
import kroki

template check(cond: bool) =
  if not cond: raiseAssert("README example failed")

type Person = object
  name: string
  age: int
  active: bool

type Page = object
  number: int
  status: string

proc readJson(dst: var Page; p: var JsonParser;
              policy: UnknownFieldPolicy) {.raises: JsonException, noinline.} =
  for field in p.jsonFields:
    if field == "number": readJson(dst.number, p, policy)
    elif field == "status": readJson(dst.status, p, policy)
    elif policy == ufReject: p.parseError(jeUnknownField)
    else: p.skipJson()

proc writeJson(w: var JsonWriter; page: Page) {.raises: JsonException, noinline.} =
  w.write "{\"number\":"
  writeJson(w, page.number)
  w.write ",\"status\":"
  writeJson(w, page.status)
  w.write "}"

proc main() {.raises: JsonException.} =
  let person = fromJson("""{"name":"Ada","age":37,"active":true}""", Person)
  check person.name == "Ada" and person.age == 37 and person.active
  check toJson(person) == """{"name":"Ada","age":37,"active":true}"""
  var ids: seq[int] = @[]
  var failures: seq[int] = @[]
  let onError = proc(e: JsonException) {.closure.} =
    failures.add JsonError(kind: e.code, pos: e.pos).pos
  for id in jsonLines[int]("1\nx\n2", onError):
    ids.add id
  check ids == @[1, 2] and failures == @[2]
  let page = fromJson("{\"number\":4,\"status\":\"ok\"}", Page)
  check page.number == 4 and page.status == "ok"
  check toJson(page) == "{\"number\":4,\"status\":\"ok\"}"

try: main()
except: check false
