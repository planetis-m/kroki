proc readIntC3[T: SomeInteger](p: var JsonParser; dst: var T) =
  # Variant C3. Errors point at the first digit that does not fit.
  p.skip()
  var pos = p.pos
  var negative = false
  if pos < p.data.len and p.data[pos] == '-':
    negative = true
    inc pos
  if pos >= p.data.len:
    p.parseError(jeIntIncomplete)
  elif not isDigit(p.data[pos]):
    p.pos = pos
    p.parseError(jeDigitExpected)
  else:
    var overflow = false
    var value = 0'u64   # unsigned `T`
    var signed = 0'i64  # signed `T`
    when T is SomeUnsignedInt:
      let cutoff = uint64(high(T)) div 10  # the largest value that takes another digit
      let cutlim = uint64(high(T)) mod 10  # the largest digit `cutoff` takes
      while pos < p.data.len and isDigit(p.data[pos]):
        let digit = uint64(ord(p.data[pos]) - ord('0'))
        if value > cutoff or (value == cutoff and digit > cutlim):
          overflow = true
          break
        value = value * 10 + digit
        inc pos
    else:
      # Accumulate toward negative, where `low(int64)` fits, so no digit
      # depends on the sign.
      let limit = if negative: int64(low(T)) else: -int64(high(T))
      {.keepOverflowFlag.}:
        while pos < p.data.len and isDigit(p.data[pos]):
          let digit = int64(ord(p.data[pos]) - ord('0'))
          signed = signed * 10
          let wrapped = overflowFlag()  # `* 10` left int64
          signed = signed - digit
          if wrapped or overflowFlag() or  # `- digit` left int64
              (sizeof(T) < 8 and signed < limit):
            overflow = true
            break
          inc pos
      # `-low(int64)` is one past `high(int64)`.
      if not overflow and not negative and signed == low(int64) and pos > 0:
        overflow = true
        dec pos
    p.pos = pos
    if overflow:
      p.parseError(jeIntOverflow)
    elif pos < p.data.len and (p.data[pos] == '.' or p.data[pos] == 'e' or p.data[pos] == 'E'):
      p.parseError(jeIntExpected)
    else:
      when T is SomeUnsignedInt:
        if negative and value != 0'u64:
          p.parseError(jeUnsignedNegative)
        else:
          dst = T(value)
      else:
        dst = if negative: T(signed) else: T(-signed)

