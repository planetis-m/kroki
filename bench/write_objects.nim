import std/options
import kroki
import std/[assertions, syncio]

template check(cond: bool) =
  if not cond: raiseAssert("bench check failed")

type
  State = enum queued, active, closed
  Record = object
    id: string
    state: State
    title: string
    enabled: bool
    alias: Option[string]
    labels: seq[string]

proc main() {.raises: JsonErrorCode.} =
  var values = newSeq[Record](200)
  for index in 0..<values.len:
    values[index] = Record(
      id: "record",
      state: active,
      title: "Known fields only",
      enabled: true,
      alias: none[string](),
      labels: @["one", "two", "three"]
    )

  var checksum = 0
  for iteration in 0..<200:
    let text = toJson(values)
    checksum += text.len
  echo checksum

try: main()
except: check false
