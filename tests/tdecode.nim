# Decoding-focused checks: scalars, containers, objects, tuples, enums and
# refs read straight into their Nim types.
import std/[assertions, math, opt, parseutils, sets, strutils, tables]
import kroki
import helpers

proc objectRoundTrip() =
  let source = """{
    "name":"\u0391\u03b8\u03ae\u03bd\u03b1",
    "count":-42,
    "enabled":true,
    "colour":"blue",
    "child":{"value":7},
    "values":[1,2,3],
    "unknown":{"deep":[false,null,"ignored"]}
  }"""
  let value = decoded(source, Sample)
  check value.name == "Αθήνα"
  check value.count == -42
  check value.colour == blue
  check value.child.get(Child()).value == 7
  check value.values == @[1, 2, 3]
  check sameSample(decoded(encoded(value), Sample), value)

proc optionalValues() =
  # null and an absent field both read as none; none writes null.
  check decoded("{\"child\":null}", Sample).child.isNone
  check decoded("{}", Sample).child.isNone
  check decoded("null", Opt[int]).isNone
  check decoded("5", Opt[int]).get(0) == 5
  check encoded(none[int]()) == "null"
  check encoded(some(5)) == "5"

proc strictEnum() =
  check decoded("\"wire_ready\"", WireStatus) == ready
  check decoded("\"wire\\u005fready\"", WireStatus) == ready
  check rejects("\"Wire_Ready\"", WireStatus)

proc escapedFieldNames() =
  check decoded("{\"na\\u006de\":\"x\"}", Sample).name == "x"
  let page = decoded("{\"num\\u0062er\":4,\"sta\\u0074us\":\"ok\"}", Page)
  check samePage(page, 4, "ok")

proc rawValues() =
  let raw = decoded(" { \"x\" : [ 1, \"\\u03b1\" ] } ", RawJson)
  check $raw == "{ \"x\" : [ 1, \"\\u03b1\" ] }"
  check string(raw) == "{ \"x\" : [ 1, \"\\u03b1\" ] }"
  check encoded(raw) == string(raw)
  check encoded(RawJson("not validated here")) == "not validated here"
  let canonical = decoded(" { \"x\" : [ 1, \"\\u03b1\" ] } ", CanonRawJson)
  check $canonical == "{\"x\":[1,\"α\"]}"
  check string(decoded("{\"\":1}", CanonRawJson)) == "{\"\":1}"
  let escapedKeys = decoded(
    """{"a\u0022b":1,"c\\d":2,"\u0001":3}""", CanonRawJson)
  check string(escapedKeys) == """{"a\"b":1,"c\\d":2,"\u0001":3}"""
  check string(decoded("-0.5e+1", RawJson)) == "-0.5e+1"
  for text in ["1e", "-", "01", ".5", "1.", "+1"]:
    check rejects(text, RawJson), text

proc integerLimits() =
  check decoded("-128", int8) == -128'i8
  check decoded("255", uint8) == 255'u8
  check decoded("-32768", int16) == low(int16)
  check decoded("32767", int16) == high(int16)
  check decoded("65535", uint16) == high(uint16)
  check decoded("-2147483648", int32) == low(int32)
  check decoded("2147483647", int32) == high(int32)
  check decoded("4294967295", uint32) == high(uint32)
  check decoded("-9223372036854775808", int64) == low(int64)
  check decoded("9223372036854775807", int64) == high(int64)
  check decoded("18446744073709551615", uint64) == high(uint64)
  for input in ["128", "-129"]:
    check rejects(input, int8), input
  check rejects("32768", int16)
  check rejects("-32769", int16)
  check rejects("65536", uint16)
  check rejects("2147483648", int32)
  check rejects("-2147483649", int32)
  check rejects("4294967296", uint32)
  check rejects("9223372036854775808", int64)
  check rejects("-9223372036854775809", int64)
  check rejects("18446744073709551616", uint64)
  # Past the cutoff before the last digit, not only on it.
  check rejects("1000", int8)
  check rejects("-1290", int8)
  check rejects("184467440737095516150", uint64)
  check rejects("-1", uint8)
  check decoded("-0", int64) == 0'i64
  # As in JSON, a leading zero is the whole number.
  check rejects("007", int8)
  check rejects("-00", int64)
  check decoded("[0,-0]", seq[int8]) == @[0'i8, 0'i8]
  check decoded("[0,-0]", seq[uint8]) == @[0'u8, 0'u8]
  check decoded("-0", uint64) == 0'u64
  check decoded("1000000000000000000", int64) == 1_000_000_000_000_000_000'i64
  check decoded("9999999999999999999", uint64) == 9_999_999_999_999_999_999'u64
  check decoded("10000000000000000000", uint64) == 10_000_000_000_000_000_000'u64
  check rejects("9999999999999999999", int64)
  check rejects("-9999999999999999999", int64)
  check decoded("-127", int8) == -127'i8
  check decoded("127", int8) == 127'i8

proc floats() =
  check decoded("-12.5e-1", float64) == -1.25
  check decoded("1.25", float32) == 1.25'f32
  check decoded("0.1", float64) == 0.1
  check rejects(".1", float64)
  check rejects("01", float64)
  check rejects("1.", float64)
  check rejects(".", float64)
  check rejects("-.", float64)
  for input in ["0.1", "2.2250738585072012e-308", "1.0000000000000001",
                "4.9406564584124654e-324", "1.7976931348623157e308"]:
    var expected = 0.0
    check parseFloat(input, expected) == input.len
    check cast[uint64](decoded(input, float64)) == cast[uint64](expected), input
  check classify(decoded("1e400", float64)) == fcInf
  for input in ["1e", "1e+", "-"]:
    check rejects(input, float64), input
  for value in [0.0, -0.0, 0.1, -12.5, 1.2345678901234567, 1.0e100, 1.0e-100]:
    check cast[uint64](decoded(encoded(value), float64)) == cast[uint64](value)
  for value in [NaN, Inf, -Inf]:
    check writeFails(value)

proc tuplesAndArrays() =
  let anonymous = decoded("[1,\"x\",true]", Triple)
  check anonymous[0] == 1 and anonymous[1] == "x" and anonymous[2]
  let named = decoded("{\"name\":\"x\",\"count\":2}", NamedTuple)
  check named.name == "x" and named.count == 2
  check encoded(named) == "{\"name\":\"x\",\"count\":2}"
  check encoded((1, "x")) == "[1,\"x\"]"
  let withUnknown = "{\"name\":\"x\",\"extra\":true,\"count\":2}"
  let tolerant = decoded(withUnknown, NamedTuple)
  check tolerant.name == "x" and tolerant.count == 2
  check rejects(withUnknown, NamedTuple, ufReject)
  check decoded("[1,2,3]", Three) == [1, 2, 3]
  discard decoded("[]", Empty)
  for input in ["[1,2]", "[1,2,3,4]"]:
    check rejects(input, Three), input

proc setsAndTables() =
  check decoded("[\"blue\"]", set[Colour]) == {blue}
  check encoded({red, blue}) == "[\"red\",\"blue\"]"

  let hashed = decoded("[1,2,2]", HashSet[int])
  check hashed.len == 2 and 1 in hashed and 2 in hashed
  let again = decoded(encoded(hashed), HashSet[int])
  check again.len == 2 and 1 in again and 2 in again

  let numbers = decoded("{\"one\":1,\"t\\u0077o\":2}", Table[string, int])
  check numbers.len == 2
  check numbers.getOrDefault("one") == 1 and numbers.getOrDefault("two") == 2

  var ordered = initTable[string, int]()
  ordered["one"] = 1
  ordered["two"] = 2
  check encoded(ordered) == "{\"one\":1,\"two\":2}"
  let reread = decoded(encoded(ordered), Table[string, int])
  check encoded(reread) == "{\"one\":1,\"two\":2}"

  let duplicate = decoded("{\"item\":{\"value\":1},\"item\":{}}", Table[string, Child])
  check duplicate.len == 1 and duplicate.getOrDefault("item").value == 0

proc rawStringCompatibility() =
  check decoded("\"\\x\"", string) == "\\x"
  check decoded("\"\\v\"", string) == "\v"
  check decoded("\"\\udc00\"", string) == "\xED\xB0\x80"
  check string(decoded("\"\\udc00\"", RawJson)) == "\"\\udc00\""

proc surrogateCompatibility() =
  for (input, expected) in [
    ("\"\\ud83d\"", "\xED\xA0\xBD"),
    ("\"\\udc3e\"", "\xED\xB0\xBE"),
    ("\"\\ud83d\\udc3e\"", "🐾"),
    ("\"\\udbff\\udfff\"", "\xF4\x8F\xBF\xBF"),
    ("\"\\ud83d\\u0061\"", "\xED\xA0\xBDa"),
    ("\"\\ud83dtext\"", "\xED\xA0\xBDtext"),
    ("\"\\ud83d\\ud83d\\udc3e\"", "\xED\xA0\xBD🐾")
  ]:
    check decoded(input, string) == expected, input
    check string(decoded(input, RawJson)) == input, input
  for input in ["\"\\u12xz\"", "\"\\ud83d\\u12xz\"", "\"\\ud83d\\u12\""]:
    check rejects(input, string), input
    check rejects(input, RawJson), input

proc holeyEnums() =
  # Holes between members spell as "" and must never match.
  check decoded("\"final\"", Holey) == last
  check decoded("\"first\"", Holey) == first
  check encoded(last) == "\"final\""
  check rejects("\"\"", Holey)
  check rejects("\"other\"", Holey)

proc nilRefsAndEnumSets() =
  let input = """{"head":{"value":1,"next":{"value":2,"next":null}},"colours":["blue"]}"""
  let linked = decoded(input, Linked)
  check linked.head != nil
  check encoded(linked) == input
  check encoded(decoded("{\"head\":null,\"colours\":[]}", Linked)) ==
    "{\"head\":null,\"colours\":[]}"
  check rejects("{\"colours\":[\"green\"]}", Linked)

proc parsejsonCompatibleDepth() =
  let accepted = repeat('[', 1_001) & repeat(']', 1_001)
  discard decoded(accepted, RawJson)
  let rejected = repeat('[', 1_002) & repeat(']', 1_002)
  check rejects(rejected, RawJson)

proc stringScanBoundaries() =
  # String values are scanned eight bytes at a time: put the first quote or
  # backslash at every offset of the first two words and of the short tail,
  # next to bytes that differ from `"` or `\` only in the high bit.
  for length in 0..20:
    for at in 0..length:
      let before = repeat('a', at)
      let after = repeat("\xa2\xdc", length - at)
      check decoded("\"" & before & "\"", string) == before
      check decoded("\"" & before & "\\n" & after & "\"", string) ==
        before & "\n" & after
      check decoded("[\"" & before & "\",\"" & after & "\"]", seq[string]) ==
        @[before, after]
      check rejects("\"" & before & after, string)

proc main() =
  objectRoundTrip()
  optionalValues()
  stringScanBoundaries()
  strictEnum()
  escapedFieldNames()
  rawValues()
  integerLimits()
  floats()
  tuplesAndArrays()
  setsAndTables()
  rawStringCompatibility()
  surrogateCompatibility()
  holeyEnums()
  nilRefsAndEnumSets()
  parsejsonCompatibleDepth()

main()
