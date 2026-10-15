import kroki
import std/[assertions, syncio]

template check(cond: bool) =
  if not cond: raiseAssert("bench check failed")

proc makePayload(): string =
  result = "["
  for index in 0..<200:
    if index > 0: result.add ','
    result.add "{\"ordinaryField\":1,\"escaped\\u0046ield\":2,\"nested\":{\"name\":\"value\"}}"
  result.add ']'

proc main() {.raises: JsonException.} =
  let payload = makePayload()
  var checksum = 0
  for _ in 0..<100:
    let value = fromJson(payload, CanonRawJson)
    checksum += string(value).len
  echo checksum

try: main()
except: check false
