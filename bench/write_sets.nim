import std/sets
import kroki
import std/result
import std/[assertions, syncio]

template check(cond: bool) =
  if not cond: raiseAssert("bench check failed")

proc main() =
  var values = initHashSet[int]()
  for value in 0..<400:
    values.incl value

  var checksum = 0
  for _ in 0..<1_000:
    case toJson(values)
    of Ok(text):
      checksum += text.len
    of Err(_):
      check false
  echo checksum

main()
