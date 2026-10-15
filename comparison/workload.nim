# Same source and inputs in all builds. No Result adapter is used here.
import std/[assertions, math, os, parseutils, syncio]
import kroki
when not defined(codeExceptions) and not defined(objectExceptions):
  import std/result

template check(cond: bool) =
  if not cond: raiseAssert("benchmark validation failed")

type
  Child = object
    enabled: bool
    ratio: float64
  Record = object
    id: int64
    name: string
    tags: seq[string]
    child: Child
  Envelope = object
    id: int

when defined(codeExceptions):
  type Raised = JsonErrorCode
elif defined(objectExceptions):
  type Raised = JsonException

when defined(codeExceptions) or defined(objectExceptions):
  proc parseLayer[T](input: string; depth: int): T {.untyped, raises: Raised, noinline.} =
    if depth == 0: result = fromJson(input, T)
    else: result = parseLayer[T](input, depth - 1)
else:
  proc parseLayer[T](input: string; depth: int): Result[T, JsonError] {.untyped, noinline.} =
    if depth == 0: result = fromJson(input, T)
    else: result = parseLayer[T](input, depth - 1)

proc consumeScalar(input: string; depth: int; checksum: var int64;
    goodCount, badCount: var int; render: bool) {.noinline.} =
  when defined(codeExceptions) or defined(objectExceptions):
    try:
      let value = parseLayer[int64](input, depth)
      checksum += value
      inc goodCount
    except Raised as e:
      when defined(codeExceptions):
        let detail = lastJsonError
      else:
        let detail = JsonError(kind: e.code, pos: e.pos)
      checksum += ord(detail.kind) + detail.pos
      if render:
        when defined(objectExceptions): checksum += e.msg.len
        else: checksum += ($detail).len
      inc badCount
    except:
      raiseAssert("unexpected exception type")
  else:
    case parseLayer[int64](input, depth)
    of Ok(value):
      checksum += value
      inc goodCount
    of Err(e):
      checksum += ord(e.kind) + e.pos
      if render: checksum += ($e).len
      inc badCount

proc consumeString(input: string; depth: int; checksum: var int64;
    goodCount, badCount: var int; render: bool) {.noinline.} =
  when defined(codeExceptions) or defined(objectExceptions):
    try:
      let value = parseLayer[string](input, depth)
      checksum += value.len
      inc goodCount
    except Raised as e:
      when defined(codeExceptions):
        let detail = lastJsonError
      else:
        let detail = JsonError(kind: e.code, pos: e.pos)
      checksum += ord(detail.kind) + detail.pos
      if render:
        when defined(objectExceptions): checksum += e.msg.len
        else: checksum += ($detail).len
      inc badCount
    except:
      raiseAssert("unexpected exception type")
  else:
    case parseLayer[string](input, depth)
    of Ok(value):
      checksum += value.len
      inc goodCount
    of Err(e):
      checksum += ord(e.kind) + e.pos
      if render: checksum += ($e).len
      inc badCount

proc consumeArray(input: string; depth: int; checksum: var int64;
    goodCount, badCount: var int; render: bool) {.noinline.} =
  when defined(codeExceptions) or defined(objectExceptions):
    try:
      let value = parseLayer[seq[int]](input, depth)
      checksum += value.len
      inc goodCount
    except Raised as e:
      when defined(codeExceptions):
        let detail = lastJsonError
      else:
        let detail = JsonError(kind: e.code, pos: e.pos)
      checksum += ord(detail.kind) + detail.pos
      if render:
        when defined(objectExceptions): checksum += e.msg.len
        else: checksum += ($detail).len
      inc badCount
    except:
      raiseAssert("unexpected exception type")
  else:
    case parseLayer[seq[int]](input, depth)
    of Ok(value):
      checksum += value.len
      inc goodCount
    of Err(e):
      checksum += ord(e.kind) + e.pos
      if render: checksum += ($e).len
      inc badCount

proc consumeRecord(input: string; depth: int; checksum: var int64;
    goodCount, badCount: var int; render: bool) {.noinline.} =
  when defined(codeExceptions) or defined(objectExceptions):
    try:
      let value = parseLayer[Record](input, depth)
      checksum += value.id + value.name.len + value.tags.len
      inc goodCount
    except Raised as e:
      when defined(codeExceptions):
        let detail = lastJsonError
      else:
        let detail = JsonError(kind: e.code, pos: e.pos)
      checksum += ord(detail.kind) + detail.pos
      if render:
        when defined(objectExceptions): checksum += e.msg.len
        else: checksum += ($detail).len
      inc badCount
    except:
      raiseAssert("unexpected exception type")
  else:
    case parseLayer[Record](input, depth)
    of Ok(value):
      checksum += value.id + value.name.len + value.tags.len
      inc goodCount
    of Err(e):
      checksum += ord(e.kind) + e.pos
      if render: checksum += ($e).len
      inc badCount

proc consumeEnvelope(input: string; depth: int; checksum: var int64;
    goodCount, badCount: var int; render: bool) {.noinline.} =
  when defined(codeExceptions) or defined(objectExceptions):
    try:
      let value = parseLayer[Envelope](input, depth)
      checksum += value.id
      inc goodCount
    except Raised as e:
      when defined(codeExceptions):
        let detail = lastJsonError
      else:
        let detail = JsonError(kind: e.code, pos: e.pos)
      checksum += ord(detail.kind) + detail.pos
      if render:
        when defined(objectExceptions): checksum += e.msg.len
        else: checksum += ($detail).len
      inc badCount
    except:
      raiseAssert("unexpected exception type")
  else:
    case parseLayer[Envelope](input, depth)
    of Ok(value):
      checksum += value.id
      inc goodCount
    of Err(e):
      checksum += ord(e.kind) + e.pos
      if render: checksum += ($e).len
      inc badCount

proc consumeWrite(value: seq[float64]; checksum: var int64;
                  goodCount, badCount: var int) {.noinline.} =
  when defined(codeExceptions) or defined(objectExceptions):
    try:
      let text = toJson(value)
      checksum += text.len
      inc goodCount
    except Raised as e:
      when defined(codeExceptions):
        let detail = lastJsonError
      else:
        let detail = JsonError(kind: e.code, pos: e.pos)
      checksum += ord(detail.kind) + detail.pos
      inc badCount
    except:
      raiseAssert("unexpected exception type")
  else:
    case toJson(value)
    of Ok(text):
      checksum += text.len
      inc goodCount
    of Err(e):
      checksum += ord(e.kind) + e.pos
      inc badCount

when defined(allocationProbe):
  proc resetMetrics() {.importc: "kroki_reset_metrics", nodecl.}
  proc getMetric(index: int): int64 {.importc: "kroki_get_metric", nodecl.}

proc main() =
  check paramCount() == 3
  let scenario = paramStr(1)
  var frequency = 0
  var iterations = 0
  discard parseBiggestInt(paramStr(2), frequency)
  discard parseBiggestInt(paramStr(3), iterations)
  check frequency >= 0 and frequency <= 100 and iterations > 0
  let recordGood = """{"id":42,"name":"a representative record name beyond the small string capacity","tags":["alpha","beta","longer tag with heap storage"],"child":{"enabled":true,"ratio":1.25}}"""
  var arrayGood = "["
  for i in 0..<256:
    if i > 0: arrayGood.add ','
    arrayGood.add $i
  arrayGood.add ']'
  let arrayBad = arrayGood & "x"
  let recordBad = if scenario == "record-early": "{\"id\":x}" else: recordGood & "x"
  let stringGood = "\"a long string with escapes \\n and Unicode \\u03b1 plus enough bytes to allocate\""
  let stringBad = "\"a long string with escapes \\n and Unicode \\u03b1 plus enough bytes to allocate\\u12\""
  let unknownGood = """{"id":42,"unknown":{"items":[1,2,3,{"text":"escaped\ntext","more":[true,null,false]}]}}"""
  let unknownBad = unknownGood & "x"
  var goodWrite: seq[float64] = @[]
  for i in 0..<64: goodWrite.add float64(i) + 0.25
  var badWrite = goodWrite
  if scenario == "write-early": badWrite[0] = NaN
  else: badWrite[63] = NaN
  # Build a deterministic 100-line batch, with errors evenly spread by a
  # permutation of [0,100). The ordinary loops use the same distribution.
  var lines = ""
  for i in 0..<100:
    lines.add(if (i * 37) mod 100 < frequency: "x\n" else: "42\n")
  var checksum: int64 = 0
  var goodCount, badCount = 0
  let occupiedBefore = getOccupiedMem()
  when defined(allocationProbe): resetMetrics()
  if scenario == "jsonlines":
    check iterations mod 100 == 0
    when defined(codeExceptions) or defined(objectExceptions):
      let handler = proc(e: Raised) {.closure.} =
        when defined(codeExceptions):
          let detail = lastJsonError
        else:
          let detail = JsonError(kind: e.code, pos: e.pos)
        checksum += ord(detail.kind) + detail.pos
        inc badCount
      for batch in 0..<iterations div 100:
        for value in jsonLines[int64](lines, handler):
          checksum += value
          inc goodCount
    else:
      for batch in 0..<iterations div 100:
        for r in jsonLines[int64](lines):
          case r
          of Ok(value):
            checksum += value
            inc goodCount
          of Err(e):
            checksum += ord(e.kind) + e.pos
            inc badCount
  else:
    for i in 0..<iterations:
      let fail = (i * 37) mod 100 < frequency
      case scenario
      of "scalar", "deep", "diagnostic":
        let input = if fail: "123456789x" else: "123456789"
        let depth = if scenario == "deep": 8 else: 0
        consumeScalar(input, depth, checksum, goodCount, badCount, scenario == "diagnostic")
      of "record-early", "record-late":
        let input = if fail: recordBad else: recordGood
        consumeRecord(input, 0, checksum, goodCount, badCount, false)
      of "array":
        let input = if fail: arrayBad else: arrayGood
        consumeArray(input, 0, checksum, goodCount, badCount, false)
      of "string":
        let input = if fail: stringBad else: stringGood
        consumeString(input, 0, checksum, goodCount, badCount, false)
      of "unknown":
        let input = if fail: unknownBad else: unknownGood
        consumeEnvelope(input, 0, checksum, goodCount, badCount, false)
      of "write-early", "write-late":
        if fail: consumeWrite(badWrite, checksum, goodCount, badCount)
        else: consumeWrite(goodWrite, checksum, goodCount, badCount)
      else: raiseAssert("unknown scenario")
  when defined(allocationProbe):
    # Snapshot before formatting output changes allocator counters.
    var metrics = default(array[3, int64])
    for i in 0..<3: metrics[i] = getMetric(i)
    let occupiedAfter = getOccupiedMem()
    echo checksum, " ", goodCount, " ", badCount, " ", metrics[0], " ", metrics[1], " ", metrics[2], " ", occupiedAfter - occupiedBefore
  else:
    echo checksum, " ", goodCount, " ", badCount
  check goodCount + badCount == iterations
  check badCount == (iterations div 100) * frequency

main()
