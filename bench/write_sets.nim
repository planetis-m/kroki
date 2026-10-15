import std/sets
import kroki
import std/[assertions, syncio]

template check(cond: bool) =
  if not cond: raiseAssert("bench check failed")

proc main() {.raises: JsonErrorCode.} =
  var values = initHashSet[int]()
  for value in 0..<400:
    values.incl value

  var checksum = 0
  for _ in 0..<1_000:
    let text = toJson(values)
    checksum += text.len
  echo checksum

try: main()
except: check false
