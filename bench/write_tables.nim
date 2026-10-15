import std/tables
import kroki
import std/[assertions, syncio]

template check(cond: bool) =
  if not cond: raiseAssert("bench check failed")

proc main() {.raises: JsonErrorCode.} =
  var values = initOrderedTable[string, int]()
  for index in 0..<200:
    values["key" & $index] = index

  var checksum = 0
  for _ in 0..<1_000:
    let text = toJson(values)
    checksum += text.len
  echo checksum

try: main()
except: check false
