# Error checks: every `JsonErrorKind` reports the right kind and byte offset,
# and the first error wins. Write errors report the output byte.
import std/[assertions, math, opt, result, strutils, tables]
import kroki
import helpers

type
  UnclosedObject = object
    value: int

proc readJson(dst: var UnclosedObject; p: var JsonParser;
              unknownFields: UnknownFieldPolicy) =
  # Abandons the object after its first field, leaving the container open so
  # `fromJson`'s final depth check reports `jeContainerUnterminated`.
  for _ in p.jsonFields:
    readJson(dst.value, p, unknownFields)
    return

proc expectError[T](input: string; typ: typedesc[T]; kind: JsonErrorKind; pos: int;
                    uf = ufSkip) {.untyped.} =
  # `case` on a Result does not compile in an untyped generic yet.
  let r = fromJson(input, T, uf)
  if r.isErr:
    let e = r.error(JsonError())
    check e.kind == kind, input
    check e.pos == pos, input
  else:
    check false, input

proc everyErrorKind() =
  expectError(" 1", Content, jeInvalid, 1)
  expectError("\"\\", string, jeEscape, 2)
  expectError("\"\\u12\"", string, jeUnicodeIncomplete, 3)
  expectError("\"\\u12xz\"", string, jeUnicodeInvalid, 3)
  expectError("\"abc", string, jeStringUnterminated, 4)
  expectError("123", string, jeStringExpected, 0)
  expectError("n", RawJson, jeNullExpected, 0)
  expectError("t", RawJson, jeBoolExpected, 0)
  expectError("-", int64, jeDigitExpected, 0)
  expectError("[1,2,x,y]", seq[int], jeDigitExpected, 5)
  expectError("99999999999999999999", int64, jeIntOverflow, 0)
  expectError("1.5", int64, jeIntExpected, 1)
  expectError("x", float64, jeNumberExpected, 0)
  expectError("[]", Sample, jeObjectExpected, 0)
  expectError("{}", seq[int], jeArrayExpected, 0)
  expectError(repeat('[', 1002) & repeat(']', 1002), RawJson, jeDepthExceeded, 1001)
  expectError("{\"x\":1", Sample, jeObjectUnterminated, 6)
  expectError("[1,2", seq[int], jeArrayUnterminated, 4)
  expectError("{\"x\":1 \"y\":2}", Sample, jeObjectCommaExpected, 7)
  expectError("[1 2]", seq[int], jeArrayCommaExpected, 3)
  expectError("{\"x\":1,}", Sample, jeObjectTrailingComma, 7)
  expectError("[1,]", seq[int], jeArrayTrailingComma, 3)
  expectError("{\"x\" 1}", Sample, jeColonExpected, 5)
  expectError("", RawJson, jeValueExpected, 0)
  expectError("{\"value\":1}", UnclosedObject, jeContainerUnterminated, 10)
  expectError("1 2", int64, jeTrailingData, 2)
  expectError("\"other\"", Holey, jeEnumExpected, 7)
  expectError("{\"name\":\"x\",\"extra\":1}", Sample, jeUnknownField, 20, ufReject)
  expectError("[1,\"x\"]", Triple, jeLengthMismatch, 7)

proc integerErrorPositions() =
  # Overflow is reported at the start of the number. For an unsigned type
  # every number with a `-` except `-0` is out of range.
  expectError("128", int8, jeIntOverflow, 0)
  expectError("-129", int8, jeIntOverflow, 0)
  expectError("[1000]", seq[int8], jeIntOverflow, 1)
  expectError("256", uint8, jeIntOverflow, 0)
  expectError("-256", uint8, jeIntOverflow, 0)
  expectError("-1", uint8, jeIntOverflow, 0)
  expectError(" -10", uint8, jeIntOverflow, 1)
  expectError("-00", uint64, jeTrailingData, 2)
  expectError("-0.5", uint8, jeIntExpected, 2)
  expectError("9223372036854775808", int64, jeIntOverflow, 0)
  expectError("-9223372036854775809", int64, jeIntOverflow, 0)
  expectError("18446744073709551616", uint64, jeIntOverflow, 0)
  expectError("184467440737095516150", uint64, jeIntOverflow, 0)
  expectError("0018446744073709551616", uint64, jeTrailingData, 1)
  expectError("+1", int8, jeDigitExpected, 0)
  expectError("[01]", seq[int], jeArrayCommaExpected, 2)
  expectError("+1.5", float64, jeNumberExpected, 0)
  expectError("1.e1", float64, jeTrailingData, 1)
  expectError("NaN", float64, jeNumberExpected, 0)
  # Skipped and raw numbers are checked with the same grammar.
  expectError("{\"name\":\"x\",\"extra\":01}", Sample, jeObjectCommaExpected, 21)
  expectError("{\"name\":\"x\",\"extra\":-}", Sample, jeDigitExpected, 21)
  expectError("1_000", int64, jeTrailingData, 1)
  expectError("-x", int8, jeDigitExpected, 0)
  expectError(" -", uint8, jeDigitExpected, 1)
  expectError("12e3", uint16, jeIntExpected, 2)
  expectError("-7E1", int32, jeIntExpected, 2)

proc firstErrorWins() =
  # Later failures are ignored; only the first recorded error is reported.
  expectError("[x,y,z]", seq[int], jeDigitExpected, 1)
  expectError("{\"a\":1,\"b\":x}", Table[string, int], jeDigitExpected, 11)

proc errorMessages() =
  # The first error wins and names the byte where it was found.
  var msg = errorOf("[1,2,x,y]", seq[int])
  check msg == "JSON at byte 5: expected digit", msg
  case fromJson("[1,2,x,y]", seq[int])
  of Ok(_): check false
  of Err(e): check e.kind == jeDigitExpected and e.pos == 5
  msg = errorOf("[1,2", seq[int])
  check msg.endsWith("unterminated array"), msg
  # A custom reader's error keeps the byte where it was recorded.
  msg = errorOf(" 1", Content)
  check msg == "JSON at byte 1: invalid value", msg
  msg = errorOf("[1,\"x\"]", Triple)
  check msg.endsWith("wrong number of elements"), msg
  msg = errorOf("{\"number\":1,}", Page)
  check msg.endsWith("trailing comma in object"), msg
  # Write errors report the output byte where they happened.
  msg = writeErrorOf(@[1.0, NaN])
  check msg == "JSON at byte 5: NaN or infinity has no JSON form", msg
  msg = writeErrorOf(FailingWrite())
  check msg == "JSON at byte 24: invalid value", msg

proc main() =
  everyErrorKind()
  integerErrorPositions()
  firstErrorWins()
  errorMessages()

main()
