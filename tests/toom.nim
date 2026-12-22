# Allocation refusal: the tester builds this file with a capped native heap
# (`-d:nimMaxHeap=4 -d:nimHardenOutOfMem`), so a value that outgrows it fails
# the decode instead of coming back truncated.
import std/[assertions, result, sets, tables]
import kroki
import helpers

proc refused[T](input: string; typ: typedesc[T]) {.untyped.} =
  check not isOom(input)
  let r = fromJson(input, T)
  check r.isErr
  if r.isErr:
    check r.error(JsonError()).kind == jeOutOfMemory

type Big = object
  pad: array[4096, int64]

proc manyStrings(count, length: int; escaped: bool): string =
  # `count` strings of `length` bytes, built at their exact size so the input
  # leaves the heap to the decoder.
  result = newStringOfCap(2 + count * (length + length div 64 + 3))
  result.add '['
  for i in 0..<count:
    if i > 0: result.add ','
    result.add '"'
    for j in 0..<length:
      if escaped and j mod 64 == 0: result.add "\\n"
      else: result.add 'a'
    result.add '"'
  result.add ']'

proc refusedSeqGrowth() =
  # 600 000 int64 elements need 4.8 MB, more than the 4 MiB heap.
  var input = "["
  for i in 0..<600_000:
    if i > 0: input.add ','
    input.add '1'
  input.add ']'
  refused(input, seq[int64])

proc refusedStrings() =
  # 10 strings of 200 kB each: the input fits, the decoded copies do not.
  let plain = manyStrings(10, 200_000, false)
  refused(plain, seq[string])
  refused(plain, seq[RawJson])
  refused(manyStrings(10, 200_000, true), seq[string])

proc refusedTableInserts() =
  var input = "{"
  for i in 0..<150_000:
    if i > 0: input.add ','
    input.add "\"k"
    input.addInt i
    input.add "\":1"
  input.add '}'
  refused(input, Table[string, int])

proc refusedSetInserts() =
  var input = "["
  for i in 0..<250_000:
    if i > 0: input.add ','
    input.addInt i
  input.add ']'
  refused(input, HashSet[int])

proc refusedRefs() =
  # 200 objects of 32 kB each.
  var input = "["
  for i in 0..<200:
    if i > 0: input.add ','
    input.add "{}"
  input.add ']'
  refused(input, seq[nil ref Big])

refusedSeqGrowth()
refusedStrings()
refusedTableInserts()
refusedSetInserts()
refusedRefs()
