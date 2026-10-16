import std/[assertions, syncio]

type
  Kind = enum noError, badInput
  JsonErrorCode = ErrorCode
  JsonException = ref object of Exception
    code: Kind
    pos: int

proc valueLeaf(): string {.raises: JsonErrorCode.} =
  raise SyntaxError

proc valueParent(): string {.raises: JsonErrorCode.} =
  var owned = "allocated value that must be released during propagation"
  defer: echo "value cleanup ", owned.len
  result = valueLeaf()

proc objectLeaf(): string {.raises: JsonException.} =
  raise JsonException(code: badInput, pos: 42, msg: "descriptive failure")

proc objectParent(): string {.raises: JsonException.} =
  result = objectLeaf()

try:
  discard valueParent()
  assert false
except JsonErrorCode as e:
  assert e == SyntaxError
  echo "value caught"

try:
  discard objectParent()
  assert false
except JsonException as e:
  assert e.code == badInput and e.pos == 42 and e.msg == "descriptive failure"
  echo "object caught"
