import std/[result, syncio, strutils]
import kroki

proc show[T](input: string; typ: typedesc[T]; name: string) {.untyped.} =
  let r = fromJson(input, T)
  if r.isErr:
    let e = r.error(JsonError())
    echo name, " ", input, " -> ", $e.kind, " @", e.pos
  else:
    echo name, " ", input, " -> ok ", $r.get(default(T))

proc main() =
  show("-", int64, "i64")
  show("[1,2,x,y]", seq[int], "seq")
  show("99999999999999999999", int64, "i64")
  show("1.5", int64, "i64")
  show("-1", uint64, "u64")
  show("128", int8, "i8")
  show("-129", int8, "i8")
  show("1000", int8, "i8")
  show("10000", int8, "i8")
  show("256", uint8, "u8")
  show("-256", uint8, "u8")
  show("-1", uint8, "u8")
  show("9223372036854775808", int64, "i64")
  show("92233720368547758080", int64, "i64")
  show("-9223372036854775809", int64, "i64")
  show("-9223372036854775808", int64, "i64")
  show("9223372036854775807", int64, "i64")
  show("18446744073709551616", uint64, "u64")
  show("18446744073709551615", uint64, "u64")
  show("184467440737095516150", uint64, "u64")
  show("0018446744073709551616", uint64, "u64")
  show("-x", int8, "i8")
  show(" -", uint8, "u8")
  show("", int64, "i64")
  show("12e3", uint16, "u16")
  show("-7E1", int32, "i32")
  show("-128", int8, "i8")
  show("127", int8, "i8")
  show("-0", uint64, "u64")
  show("-0", int64, "i64")
  show("+5", int64, "i64")
  show("+5", uint64, "u64")
  show("1_000", int64, "i64")
  show("1_000", uint32, "u32")
  show("-+5", uint64, "u64")
  show("007", int32, "i32")
  show("4294967296", uint32, "u32")
  show("-2147483649", int32, "i32")

main()
