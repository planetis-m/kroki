# Encoding checks: writer output and round trips through `toJson`/`fromJson`.
import std/assertions
import kroki
import helpers

proc integerSerializationBoundaries() {.raises.} =
  for value in [0'i64, 9, 10, 99, 100, 101, 9_999, 10_000, -1, -99, -100]:
    check decoded(encoded(value), int64) == value
  check decoded(encoded(low(int64)), int64) == low(int64)
  check decoded(encoded(high(int64)), int64) == high(int64)
  check decoded(encoded(high(uint64)), uint64) == high(uint64)

proc stringSerialization() {.raises.} =
  check encoded("line\nbreak") == "\"line\\nbreak\""
  check encoded("\xff") == "\"\xff\""
  check encoded("\v\x0e\x1f") == "\"\\u000b\\u000E\\u001F\""

proc main() {.raises.} =
  integerSerializationBoundaries()
  stringSerialization()

try:
  main()
except:
  raiseAssert("unexpected ValueError")
