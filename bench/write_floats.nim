import kroki
import std/result
import std/[assertions, syncio]

template check(cond: bool) =
  if not cond: raiseAssert("bench check failed")

proc main() =
  # Mostly full-length values over a wide range of exponents, some short ones.
  var values: seq[float64] = @[]
  var value = 0.1
  for index in 0..<1_000:
    values.add value
    value = value * 1.37 + 0.013
    if index mod 3 == 0: values.add float64(index) / 4.0
    if value > 1e200: value = 1e-200

  var checksum = 0
  for iteration in 0..<50:
    case toJson(values)
    of Ok(text):
      checksum += text.len
    of Err(_):
      check false
  echo checksum

main()
