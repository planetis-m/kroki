# Customization checks: `readJson`/`writeJson` overloads, `jsonFields`,
# `parseError`, `writeError` and unknown-field policy.
import std/[assertions, opt, strutils]
import kroki
import helpers

proc customUnion() =
  let textContent = decoded("\"hello\"", Content)
  check textContent.kind == text
  check textContent.body == "hello"
  let partContent = decoded("[\"a\",\"b\"]", Content)
  check partContent.kind == parts
  check partContent.items == @["a", "b"]
  check encoded(Content(kind: parts, items: @["a", "b"])) == "[\"a\",\"b\"]"

proc customObjectAndWriter() =
  let page = decoded("{\"number\":4,\"status\":\"ok\"}", Page)
  check samePage(page, 4, "ok")
  check samePage(decoded("{\"number\":4,\"extra\":[1],\"status\":\"ok\"}", Page), 4, "ok")
  check encoded(page) == "{\"number\":4,\"status\":\"ok\"}"
  check writeFails(FailingWrite())

proc customOpenObject() =
  let value = decoded("{\"one\":1,\"t\\u0077o\":2,\"\":3}", OpenObject)
  check value.fields == @[("one", 1), ("two", 2), ("", 3)]

type Prefixed = object
  ## Writes only the part of `text` before the first `|`.
  text: string

proc writeJson(w: var JsonWriter; value: Prefixed) =
  let stop = value.text.find('|')
  w.escapeJson(value.text.toOpenArray(0, (if stop < 0: value.text.len else: stop) - 1))

proc customEscapedView() =
  check encoded(Prefixed(text: "a\"b\n|rest")) == "\"a\\\"b\\n\""
  check encoded(Prefixed(text: "|rest")) == "\"\""
  check encoded(Prefixed(text: "plain")) == "\"plain\""

proc customEnumFallback() =
  check decoded("\"in_progress\"", ResponseStatus) == inProgress
  check decoded("\"incompl\\u0065te\"", ResponseStatus) == incomplete
  check decoded("\"delayed\"", ResponseStatus) == unknown
  check encoded(inProgress) == "\"in_progress\""

proc unknownFieldPolicy() =
  check rejects("{\"name\":\"x\",\"extra\":1}", Sample, ufReject)
  let msg = errorOf("{\"number\":4,\"ex\\u0074ra\":1}", Page, ufReject)
  check msg.endsWith("unknown field"), msg

proc main() =
  customUnion()
  customObjectAndWriter()
  customOpenObject()
  customEscapedView()
  customEnumFallback()
  unknownFieldPolicy()

main()
