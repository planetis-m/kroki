import std/tables
import kroki
import std/result
import std/[assertions, syncio]

template check(cond: bool) =
  if not cond: raiseAssert("bench check failed")

proc makePayload(): string =
  result = "{"
  for index in 0..<200:
    if index > 0: result.add ','
    result.add "\"key"
    result.add $index
    result.add "\":"
    result.add $index
  result.add '}'

proc main() =
  let payload = makePayload()
  var checksum = 0
  for iteration in 0..<2000:
    case fromJson(payload, Table[string, int])
    of Ok(values):
      check values.len == 200
      checksum += values.getOrDefault("key" & $(iteration mod 200))
    of Err(_):
      check false
  echo checksum

main()
