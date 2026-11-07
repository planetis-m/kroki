import std/syncio

proc f(a, b, c: int64): int64 =
  result = a
  {.keepOverflowFlag.}:
    result = result + b * c
    if overflowFlag():
      result = 0

echo f(1, 2, 3)
