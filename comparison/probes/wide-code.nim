# Expected backend failure: propagation is lowered through the one-byte
# system ErrorCode ABI even though this enum needs more than one byte.
import std/[assertions, syncio]

type Code = enum none, bad = 300
proc leaf() {.raises: Code, noinline.} = raise bad
proc parent() {.raises: Code, noinline.} = leaf()
try:
  parent()
  echo "lost exception"
  assert false
except Code as e:
  echo "caught code ", ord(e)
  assert e == bad
