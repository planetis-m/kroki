import kroki
import std/result
import std/[assertions, syncio]

template check(cond: bool) =
  if not cond: raiseAssert("bench check failed")

proc makePayload(): string =
  result = "["
  for index in 0..<1_000:
    if index > 0: result.add ','
    result.add $((index * 7_919) mod 1_000_000_007)
  result.add ']'

proc main() =
  let payload = makePayload()
  var checksum = 0'i64
  for iteration in 0..<100:
    case fromJson(payload, seq[uint64])
    of Ok(values):
      check values.len == 1_000
      checksum += int64 values[iteration mod values.len]
    of Err(_):
      check false
  echo checksum

main()
