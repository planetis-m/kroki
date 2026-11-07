proc readIntC2[T: SomeInteger](p: var JsonParser; dst: var T) =
  # Variant C2. Errors point at the first digit that does not fit.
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
      # Each digit carries the sign, so `low(T)` needs no special case.
      let sign = if negative: -1'i64 else: 1'i64
      {.keepOverflowFlag.}:
        while pos < p.data.len and isDigit(p.data[pos]):
          let digit = int64(ord(p.data[pos]) - ord('0'))
          let step = sign * digit
          signed = signed * 10
          let wrapped = overflowFlag()  # `* 10` left int64
          signed = signed + step
          if wrapped or overflowFlag() or  # `+ step` left int64
              (sizeof(T) < 8 and (signed < int64(low(T)) or signed > int64(high(T)))):
            overflow = true
            break
          inc pos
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
        dst = T(signed)

