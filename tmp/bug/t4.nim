proc f(a, b, c: int64): int64 =
  {.keepOverflowFlag.}:
    result = a + b * c

discard f(1, 2, 3)
