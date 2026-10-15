import kroki
import std/[assertions, syncio]

template check(cond: bool) =
  if not cond: raiseAssert("bench check failed")

proc main() {.raises: JsonException.} =
  var checksum = 0
  for value in 0..<100_000:
    let text = toJson(value mod 10)
    checksum += text.len
  echo checksum

try: main()
except: check false
