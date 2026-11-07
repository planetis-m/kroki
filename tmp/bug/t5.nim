proc f(a, b, c: int64): int64 =
  {.keepOverflowFlag.}:
    let t = b * c
    result = a + t

discard f(1, 2, 3)
