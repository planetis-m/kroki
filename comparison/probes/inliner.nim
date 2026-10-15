# Expected to fail without noinline on middle, on the recorded compiler.
import std/[assertions, syncio]

type Code = enum none, bad

proc leaf() {.raises: Code, noinline.} = raise bad
proc middle() {.raises: Code.} =
  leaf()
  echo "unreachable"
proc outer(): int {.raises: Code, noinline.} =
  middle()
  result = 42

try:
  let value = outer()
  echo "lost exception, returned ", value
  assert false
except Code as e:
  assert e == bad
  echo "caught"
