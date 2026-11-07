import std/syncio

proc f(a, b, c: int64): int64 =
  result = a
  {.keepOverflowFlag.}:
    let t = b * c
    result = result + t
    if overflowFlag():
      result = 0

echo f(1, 2, 3)
