# Integers of every width, read through `fromJson`.
import std/[assertions, parseutils]
import kroki
import helpers

proc reads[T](s: string; expected: T) {.untyped.} =
  check decoded(s, T) == expected, s

proc overflows[T](s: string) {.untyped.} =
  check errorOf(s, T) == "JSON at byte 0: integer overflow", s

proc grammar[T]() {.untyped.} =
  reads[T]("0", T(0))
  reads[T]("-0", T(0))
  reads[T]("123", T(123))
  for s in ["", " ", "x", "-", "+", "--1", "-+1", "+1", "-x", "_1", "Съешь"]:
    check errorOf(s, T) != "", s
  for s in ["00", "-00", "0123", "12x", "10_0", "1-"]:
    check errorOf(s, T) != "", s
  for s in ["12.5", "12e1", "12E1"]:
    check errorOf(s, T) == "JSON at byte 2: expected integer", s

grammar[int8]()
grammar[int16]()
grammar[int32]()
grammar[int64]()
grammar[int]()
grammar[uint8]()
grammar[uint16]()
grammar[uint32]()
grammar[uint64]()
grammar[uint]()

proc agrees[T](s: string) {.untyped.} =
  # `s` is a whole number, without leading zeros. `std/parseutils` reads it at
  # 64 bits, and the range of `T` decides the rest.
  when T is SomeUnsignedInt:
    var wide = 0'u64
    if parseBiggestUInt(s, wide) > 0 and wide <= uint64(high(T)):
      reads[T](s, T(wide))
    else:
      overflows[T](s)
  else:
    var wide = 0'i64
    if parseBiggestInt(s, wide) > 0 and wide >= int64(low(T)) and
        wide <= int64(high(T)):
      reads[T](s, T(wide))
    else:
      overflows[T](s)

proc exhaustive[T]() {.untyped.} =
  # every value of `T` and one past each end
  let first = int64(low(T))
  let last = int64(high(T))
  overflows[T]($(first - 1))
  overflows[T]($(last + 1))
  var v = first
  while v <= last:
    reads[T]($v, T(v))
    inc v

exhaustive[int8]()
exhaustive[uint8]()
exhaustive[int16]()
exhaustive[uint16]()

block: # 20 digits and more, around where a `uint64` sum wraps
  for s in ["18446744073709551616", "18446744073709551617", "19999999999999999999",
            "20000000000000000000", "36893488147419103232", "99999999999999999999",
            "100000000000000000000", "184467440737095516160"]:
    overflows[uint64](s)
    overflows[int64](s)
    overflows[int64]("-" & s)
    overflows[uint8](s)
  reads[uint64]("10000000000000000000", 10_000_000_000_000_000_000'u64)
  overflows[int64]("10000000000000000000")
  overflows[int64]("-18446744073709551615")

block: # 64 bits: random values of every length, and the ends
  var x = 0x9E3779B97F4A7C15'u64
  for k in 0 ..< 20000:
    x = x xor (x shl 13)
    x = x xor (x shr 7)
    x = x xor (x shl 17)
    let shifted = x shr (k mod 64)
    reads[uint64]($shifted, shifted)
    agrees[int64]($cast[int64](shifted))
    agrees[int32]($cast[int64](shifted))
    agrees[uint32]($shifted)
  for s in ["9223372036854775807", "9223372036854775808", "-9223372036854775808",
            "-9223372036854775809", "18446744073709551615", "18446744073709551616",
            "99999999999999999999", "-99999999999999999999", "4294967295",
            "4294967296", "2147483647", "2147483648", "-2147483648", "-2147483649"]:
    agrees[int64](s)
    agrees[uint64](s)
    agrees[int32](s)
    agrees[uint32](s)
    agrees[int](s)
    agrees[uint](s)
