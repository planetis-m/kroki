# Allocation refusal: the tester builds this file with a capped native heap
# (`-d:nimMaxHeap=4 -d:nimHardenOutOfMem`), so a seq that outgrows it fails
# the decode instead of coming back truncated.
import std/[assertions, result]
import kroki
import helpers

proc refusedSeqGrowth() =
  # 600 000 int64 elements need 4.8 MB, more than the 4 MiB heap.
  var input = "["
  for i in 0..<600_000:
    if i > 0: input.add ','
    input.add '1'
  input.add ']'
  check not isOom(input)
  let r = fromJson(input, seq[int64])
  check r.isErr
  if r.isErr:
    check r.error(JsonError()).kind == jeOutOfMemory

refusedSeqGrowth()
