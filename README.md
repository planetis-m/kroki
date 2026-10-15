<!-- Examples are mirrored in tests/treadme.nim. -->
# kroki: code-only exceptions experiment

Typed JSON for Nimony. This isolated branch compares `JsonErrorCode` exceptions
with the unchanged Result API at commit `90f5ada` and the other experimental
branch. See [the comparison report](comparison/REPORT.md) for measurements,
compiler limitations, and the recommendation. Nothing has been merged.

`fromJson` returns the requested value and `toJson` returns a string. Both
are declared `{.raises: JsonErrorCode.}`; there is no `std/result` import in the
library. Syntax validation, byte offsets, raw bytes, unknown-field policies,
and supported mappings match the baseline.

## Quick start

```nim
import std/syncio
import kroki

type Person = object
  name: string
  age: int
  active: bool

proc main() {.raises: JsonErrorCode.} =
  let person = fromJson("""{"name":"Ada","age":37,"active":true}""", Person)
  echo person.name
  echo toJson(person)

try: main()
except JsonErrorCode as e: echo $lastJsonError
except: echo "unexpected exception type"
```

`JsonErrorCode` aliases `JsonErrorKind`. Catch the enum and immediately copy
`lastJsonError` if you need its `kind` and byte `pos`. This thread-local slot
is overwritten by the next failure on the same thread; it is a workaround
for a compiler bug with plain object exception values. `$lastJsonError`
formats the same descriptive message as the baseline. Text is created on demand.

## Recover after bad JSON Lines

An exception escaping an iterator stops iteration. To preserve recovery, this
branch requires a non-raising per-line error handler and yields valid values:

```nim
var ids: seq[int] = @[]
var failures: seq[int] = @[]
let onError = proc(e: JsonErrorCode) {.closure.} =
  failures.add lastJsonError.pos
for id in jsonLines[int]("1\nx\n2", onError):
  ids.add id
# ids == @[1, 2]; failures == @[2]
```

The handler runs in line order. Offsets refer to the complete input. Exceptions
from the consumer's loop body are outside the iterator's decode handler.

## Custom readers and writers

Use the same `readJson` / `writeJson` overloads and parser/writer operations as
the baseline. Add the typed effect and `noinline` to custom overloads:

```nim
type Page = object
  number: int
  status: string

proc readJson(dst: var Page; p: var JsonParser;
              policy: UnknownFieldPolicy) {.raises: JsonErrorCode, noinline.} =
  for field in p.jsonFields:
    if field == "number": readJson(dst.number, p, policy)
    elif field == "status": readJson(dst.status, p, policy)
    elif policy == ufReject: p.parseError(jeUnknownField)
    else: p.skipJson()

proc writeJson(w: var JsonWriter; page: Page) {.raises: JsonErrorCode, noinline.} =
  w.write "{\"number\":"
  writeJson(w, page.number)
  w.write ",\"status\":"
  writeJson(w, page.status)
  w.write "}"
```

`parseError` and `writeError` immediately propagate the first failure. Code
after a failed read/write does not execute; `defer` still executes. The
`noinline` annotations work around a verified Nimony inliner bug that can
lose a raised error. Small raising library overloads and entry points carry
the same protection. This requirement affects both speed and maintainability.

## Build and validate

Use the exact Nimony checkout recorded in the report. Put `src` on the
module path and import `kroki`. The library remains one source file with only
stdlib dependencies.

```sh
nimony c -r tests/tester.nim
bench/cachegrind.sh
```

The existing assertions run through a test-only Result adapter; it is never
imported by the library or the comparison workloads. Native exception tests
check propagation, cleanup, context retention, and JSON Lines recovery.
The README examples have native tests in `tests/treadme.nim`; original README
coverage remains in `tests/tlegacy_examples.nim`.

kroki is available under the MIT license.
