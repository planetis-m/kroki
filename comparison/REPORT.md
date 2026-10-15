# Error-handling comparison for kroki / Nimony

Recommend keeping the current `std/result` API. Exceptions have useful call-site
composition, and code exceptions win some individual workloads, but neither
experimental implementation is a general performance improvement. The baseline
already keeps errors in parser/writer state and wraps them only at entry points;
it does not pay for a Result at every parser step. It also avoids the compiler
workarounds and context-lifetime rules needed by these prototypes.

This recommendation is for this toolchain and these implementations. It is not
a claim that exceptions or Result are inherently faster.

## Implementations and isolation

| Approach | Branch / worktree | Public result and failure |
| --- | --- | --- |
| Baseline | Original checkout; `90f5ada28939e512a4d572ba72e53352bd644426` | `Result[T, JsonError]`, `Result[string, JsonError]`; sticky errors internally |
| Code exception | `experiment/error-code`, `/tmp/kroki-error-code` | Ordinary values, `{.raises: JsonErrorCode.}`; enum plus thread-local diagnostic |
| Exception object | `experiment/error-object`, `/tmp/kroki-error-object` | Ordinary values, `{.raises: JsonException.}`; `ref object of Exception` with code, position, message |

The baseline revision actually calls its error `JsonError`, not
`JsonErrorCode`. The code prototype defines `JsonErrorCode = JsonErrorKind`.
Both experimental libraries are single files with stdlib dependencies and no
`std/result` import. The baseline checkout and its committed benchmark baseline
have not been changed, and neither branch has been merged.

The scanners, number grammar, Unicode behavior, RawJson preservation, mappings,
unknown-field policies, first error code, and error offsets are unchanged.
Exceptions terminate failed reads/writes immediately. Custom code after the
failing call consequently does not execute; this is an intentional observable
control-flow difference, not an assertion of identical side effects.

JSON Lines preserves values, error positions, event order and continuation after
bad lines through a required non-raising callback. It yields successful values.
An exception-only iterator cannot retain the baseline's per-item Result API and
also resume after an exception escapes it. This API adaptation is necessary;
pretending the original call sites remain source compatible would be misleading.

## Measurement conditions

- Nimony `0.6.3 [linux; amd64]`, checkout `5574918dc22ae47477575f5dd572358c793f72bf`.
- Existing local `std/result` sink-parameter patch retained for **all** builds;
  exact diff and SHA-256 are recorded in `results/manifest.json`. No compiler or
  stdlib files were changed for this task.
- Intel Core Ultra 5 225H, Linux x86-64, CPU 0 affinity;
  `gcc (GCC) 16.2.1 20260819 (Red Hat 16.2.1-2)`. Default atomicArc memory management and native allocator.
- Identical workload source, fixed data, `-d:release` / gcc `-O3 -g`, checks on.
  Profiling symbols do not enter the stripped size comparison. No danger-mode
  performance claims; danger is part of correctness testing only.
- Cachegrind, `--cache-sim=no --branch-sim=yes`, 2,000 operations per case.
  Counters include identical input preparation, startup and checksum output;
  small scalar cases therefore include a substantial fixed component. Raw
  totals are reported rather than treating them as isolated parser instructions.
  Twelve repeat cases matched exactly, including after the final build.
- Hyperfine: three warmups and ten runs, all three commands together. Cases
  whose medians were within three standard deviations were repeated in reverse
  order. Tables combine forward/reverse samples when present. Full sample
  distributions, spread and operation counts are retained.
- The shortest initial scalar batches were additionally replaced by longer
  20-million-operation (success) and 10-million-operation (failure) batches
  in both orders to check startup bias; original observations are retained.
- Latency is **amortized serial batch time / operations**, including loop,
  dispatch and error inspection. It is not an individually timed request or
  request-level p95/p99. Throughput is operations / batch time. Startup remains
  in the measurements; small differences, especially below a few percent,
  are not evidence of a reliable timing advantage.

Inputs are constructed before the measured allocation region. A deterministic
permutation distributes 0%, 1%, 10%, 50% and 100% failures evenly in each 100
operations. The same inputs and iteration counts are used across approaches.
Record and array failures occur after decoding allocated data; record-early
fails before allocations. String failures follow escape/Unicode work. Unknown
fields include nested arrays and objects. Deep propagation uses eight additional
recursive layers. Writer cases contain 64 floats with NaN first or last.
JSON Lines uses batches of 100 lines; its operation unit is one nonempty line.
The diagnostic workload consumes the same formatted error text in all variants.

## Representative latency results

Median ns/operation; parenthesized percentages are latency changes from the
baseline (positive is slower). Complete 55-case results follow below.

| Workload | Errors | Result | Code exception | Exception object |
| --- | ---: | ---: | ---: | ---: |
| scalar | 0% | 13.54 | 12.56 (-7.2%) | 12.70 (-6.2%) |
| scalar | 100% | 18.41 | 18.16 (-1.3%) | 73.52 (+299.4%) |
| deep | 10% | 14.46 | 20.07 (+38.8%) | 25.29 (+74.9%) |
| record-late | 0% | 163.32 | 180.47 (+10.5%) | 181.95 (+11.4%) |
| record-late | 1% | 164.81 | 181.24 (+10.0%) | 191.86 (+16.4%) |
| record-late | 10% | 167.83 | 184.88 (+10.2%) | 199.13 (+18.7%) |
| record-late | 100% | 174.89 | 189.43 (+8.3%) | 260.58 (+49.0%) |
| array | 0% | 1230.78 | 1291.11 (+4.9%) | 1292.40 (+5.0%) |
| string | 100% | 76.60 | 75.01 (-2.1%) | 131.52 (+71.7%) |
| unknown | 10% | 86.77 | 96.28 (+11.0%) | 97.91 (+12.8%) |
| write-early | 100% | 1194.43 | 19.89 (-98.3%) | 78.40 (-93.4%) |
| write-late | 100% | 1201.42 | 1207.32 (+0.5%) | 1249.15 (+4.0%) |
| jsonlines | 10% | 6.14 | 7.32 (+19.2%) | 13.51 (+119.9%) |
| jsonlines | 100% | 4.41 | 12.07 (+173.8%) | 72.16 (+1537.1%) |
| diagnostic | 100% | 71.00 | 70.18 (-1.2%) | 85.89 (+21.0%) |

Instruction counts and elapsed time answer different questions. Direct scalar
parsing illustrates this: an exception variant can execute more instructions
and still have a lower median elapsed time. Allocation-heavy record parsing and
eight-layer propagation generally favor the baseline on this machine. The
deep baseline benefits from C optimization of forwarding recursion; it is not
a measurement of an identical stack shape under each API.

An early writer failure is the major exception win. The baseline records NaN,
then finishes traversing and writing the other 63 floats. Both exception
variants stop immediately. Treat this as avoided work from immediate
propagation, not proof of cheaper exception machinery. The last-element NaN
case controls most of that difference. A future sticky-writer early-exit
change would need its own measurements and is outside this unchanged-baseline
comparison.

The object variant constructs its message even when the consumer only needs a
code. When every failure actually needs text (`diagnostic`), the baseline and
code variants also format it, so much of the apparent object allocation tax
becomes shared work. Keeping error text lazy matters independently of the
choice of propagation mechanism.

## Allocations and binary size

Each cell is native allocator block allocations / requested bytes **per
operation**, with setup excluded. Reallocations that obtain a new block count
as a block allocation; in-place growth does not. Counts come from injected
counters at `rawAlloc` / `rawDealloc` in generated C in separate profiling
builds, before gcc optimization. Public allocation wrappers were unsuitable
because Nimony inlines past them. No stdlib source was edited and no allocation
instrumentation is present in timed or Cachegrind binaries. Requested bytes
are before allocator rounding and do not mean OS page traffic or RSS.

| Workload | Errors | Result blocks / bytes | Code blocks / bytes | Object blocks / bytes |
| --- | ---: | ---: | ---: | ---: |
| scalar | 0% | 0.00 / 0.0 | 0.00 / 0.0 | 0.00 / 0.0 |
| scalar | 100% | 0.00 / 0.0 | 0.00 / 0.0 | 3.00 / 141.0 |
| diagnostic | 100% | 2.00 / 93.0 | 2.00 / 93.0 | 3.00 / 141.0 |
| record-late | 0% | 5.00 / 322.0 | 5.00 / 322.0 | 5.00 / 322.0 |
| record-late | 100% | 5.00 / 322.0 | 5.00 / 322.0 | 8.00 / 467.0 |
| array | 0% | 12.00 / 6536.0 | 12.00 / 6536.0 | 12.00 / 6536.0 |
| string | 100% | 2.00 / 210.0 | 2.00 / 210.0 | 5.00 / 365.0 |
| write-early | 100% | 5.00 / 1050.0 | 0.00 / 0.0 | 3.00 / 160.0 |
| write-late | 100% | 5.00 / 1050.0 | 5.00 / 1050.0 | 8.00 / 1214.0 |
| jsonlines | 100% | 0.00 / 0.0 | 0.00 / 0.0 | 3.00 / 144.9 |

Scalar object failures allocate one exception object plus message-construction
storage: three blocks total. Formatting on demand alone uses two blocks here.
All 165 allocation cases freed the same number of blocks they allocated and
returned to their initial live native-heap occupancy. This checks these
workloads; it is not a general proof about out-of-memory recovery or every
possible custom overload.

| Application harness | Stripped ELF bytes | GNU `size` text column |
| --- | ---: | ---: |
| baseline | 121,592 | 116,583 |
| code | 129,784 | 119,431 |
| object | 133,880 | 123,039 |

These are complete executables containing all workload specializations and
runtime support, not standalone kroki library sizes. They share the same build
flags, input cases and output logic.

## Ergonomics and maintainability

| Concern | Result baseline | Code exception | Exception object |
| --- | --- | --- | --- |
| Ordinary success | Match/unpack a Result at an API boundary | Plain returned values compose inside one try or raising function | Same plain-value composition |
| Internal plumbing | Sticky state; straight-line custom overloads | Typed raises annotations propagate through reader/writer chain | Same annotations and propagation |
| Error ownership | Self-contained kind + byte position | Enum is local, but snapshot `lastJsonError` before another failure | Owned code, position and text survive nested errors |
| Expected bad records | Natural per-record Result and JSONL iteration | JSONL needs callback for recovery | JSONL needs callback for recovery |
| Type safety | Checked `Result[T, JsonError]` and reader/writer concepts | Checked concepts and typed raise syntax, but backend only works for this small enum range | Checked concepts and typed ref exception; RTTI-based catch |
| Diagnostics | Format only when needed; no automatic stack trace | Same lazy text, plus mutable thread-local-context rule | Immediately inspectable message; no automatic stack trace field in current Exception |
| Extending error kinds | Update enum + compile-time message table | Same, with current one-byte error ABI limitation | Same table; adding context fields changes object layout and construction |
| Compiler dependence | Existing Result sum-type support; tests avoid known untyped-generic case limitation | Required noinline barriers; unsupported plain-object exception values | Same inlining workaround; heap/TLS/RTTI machinery |

For this project, exceptions save less boilerplate than they would in a parser
returning Result from every helper. The baseline already checks once at entry
points. Both prototypes add effect annotations to most parsing operations,
and custom overloads need the same effect and the inlining protection. Retaining
`hasError` and first-error state also retains the small diagnostic inside the
parser/writer; exceptions are not a way to delete all state checks in this
minimal comparison.

The code-only diagnostic slot is an explicit compromise. Threads have separate
slots, but nested operations on one thread overwrite the slot. A handler must
save the diagnostic before invoking anything else that can fail. New public
state is needed because a caller cannot retrieve a destroyed parser's byte
position using an ordinary custom reader. The object form gives much better
context ownership at the cost of allocation and eager formatting.

## Verified Nimony behavior and limitations

The older error-handling skill and some local porting documentation describe
only flat ErrorCode exceptions. The checked-out compiler supports more syntax:
`sempragmas.nim` accepts a type after `raises`, `semRaise` checks the raised type,
and upstream tests exercise custom values and ref exceptions. Executable probes
were used rather than assuming support from syntax alone.

1. `probes/typed.nim` passes: enum code 31 propagates, cleanup runs, and a
   `ref object of Exception` preserves its message and fields.
2. `probes/value-object-unsupported.nim` fails C compilation: a plain object
   declared as the raises type is assigned to the generated system ErrorCode
   result slot. The semantic checker accepted it. This prevents using the
   baseline's entire `{kind, pos}` value directly as the exception payload.
3. `probes/inliner.nim` fails at runtime: a raising middle routine is inlined,
   a failing call jumps past assignment to its propagation temporary, and the
   outer routine reports success. The JSONL release test initially accepted a
   bad line for this reason. Small reader/writer overloads, custom overloads,
   and entry points are marked noinline in both variants. The timings include
   that real workaround; they are not predictions for a fixed compiler.
4. `probes/wide-code.nim` produces a C warning converting enum value 300 to 44
   through the byte-sized ErrorCode ABI, plus a generated-C handler error.
   The current 0..31 JSON enum fits; arbitrary larger custom codes do not have
   verified correct backend support. Extending the enum beyond this range
   requires compiler work or renewed verification.
5. An early object prototype also emitted `return;` inside an aggregate-returning
   typed handler. The generated-C excerpt is retained. Explicit catch-all
   failure arms and the noinline boundaries avoid that observed configuration;
   the smaller current protected-handler smoke test passes. This observation
   is not claimed as an independently minimized general handler bug.

`src/hexer/eraiser.nim` lowers raises to an ErrorCode plus success value and
branches, with explicit cleanup and gotos. `src/nimony/derefs.nim` lowers ref
exceptions through the thread-local `exc` slot and a Failure code, then performs
RTTI matching at the handler. There is no setjmp/longjmp-based unwinding in
these generated binaries. Heap objects and messages are therefore optional
payload costs, separate from the checked-return propagation machinery.

No compiler changes or upstream issue submissions were made.

## Validation

- Baseline: all seven original topic files, debug/release/danger/ASan: 28 passes.
- Each variant: all original assertions preserved through test-only adapters,
  original README coverage retained in `tlegacy_examples.nim`, plus native
  README and exception tests: 36 configurations passed per variant.
- Native tests verify direct success/failure, exact code/message/position,
  propagation across calls, cleanup, code after a failure not executing,
  saved diagnostic context, JSONL continuation, ordering and absolute offsets,
  and consumer-loop exceptions not being intercepted by JSONL decoding.
- All 55 benchmark cases have equal checksums, successes and failures across
  all three approaches, both normal and allocation-instrumented builds.
- All 23 existing focused benchmarks were migrated to native exception call
  sites in the variants and measured with `bench/cachegrind.sh --update`.
  The baseline was measured without --update. Only experimental branches have
  updated `bench/baseline.txt` files.
- The project's ASan configuration checks stack/globals/libc access; the native
  pooled allocator is not fully instrumented by ASan. Heap accounting here is
  a separate workload-specific check, not a replacement for memory-safety tests.

## Inlining control

A supplemental diagnostic keeps the baseline Result implementation and adds
only the same noinline barriers at reader/writer overloads and entry points.
It is stored under `controls/`, never written into the baseline checkout, and
is not a fourth proposed API. Its checksum is validated against the originals.
This helps distinguish a compiler workaround from an inherent API property.

| Workload | Errors | Baseline Ir | Result + noinline Ir | Code exception Ir | Object Ir |
| --- | ---: | ---: | ---: | ---: | ---: |
| scalar | 0% | 980,312 | 1,026,323 | 1,020,399 | 1,030,399 |
| scalar | 100% | 1,068,090 | 1,108,087 | 1,114,177 | 2,814,177 |
| deep | 0% | 984,282 | 1,030,279 | 1,232,369 | 1,244,369 |
| record-late | 0% | 8,601,094 | 8,777,119 | 8,933,181 | 8,937,195 |
| record-late | 10% | 8,608,279 | 8,784,471 | 8,943,161 | 9,102,965 |
| array | 0% | 87,650,507 | 90,990,518 | 92,034,594 | 92,034,580 |
| write-early | 0% | 58,740,887 | 58,876,912 | 59,772,974 | 59,766,988 |
| write-late | 100% | 58,030,879 | 58,176,871 | 58,996,961 | 60,728,961 |
| jsonlines | 100% | 493,166 | 551,188 | 521,260 | 2,245,874 |

The scalar-success control executes 1,026,323 instructions versus 980,312 for
the original Result build and 1,020,399 for code exceptions. Much of this
particular instruction-count difference comes from the inlining protection,
not an inherent advantage of the Result representation. The array control
shows the same sensitivity; additional propagation costs remain visible in
the deeper-call workload.

Interpret the control as a compiler sensitivity check, not a correction factor
to subtract from latency. Inlining can change code layout, calling conventions
and optimization opportunities non-additively.

## Full comparison data

`results/comparison.csv` and `.json` contain throughput, amortized latency,
run-to-run spread, raw instruction and branch counts, and allocator data for
all approaches and frequencies. Positive latency percentages below mean slower
than the Result baseline. Small differences remain subject to timing noise.

| Workload | Errors | Result ns/op | Code ns/op (change) | Object ns/op (change) |
| --- | ---: | ---: | ---: | ---: |
| scalar | 0% | 13.54 | 12.56 (-7.2%) | 12.70 (-6.2%) |
| scalar | 1% | 13.43 | 12.64 (-5.9%) | 13.27 (-1.2%) |
| scalar | 10% | 14.36 | 13.53 (-5.7%) | 19.01 (+32.4%) |
| scalar | 50% | 15.81 | 15.49 (-2.0%) | 43.87 (+177.5%) |
| scalar | 100% | 18.41 | 18.16 (-1.3%) | 73.52 (+299.4%) |
| deep | 0% | 13.72 | 19.08 (+39.1%) | 19.60 (+42.9%) |
| deep | 1% | 13.77 | 19.18 (+39.3%) | 20.23 (+46.9%) |
| deep | 10% | 14.46 | 20.07 (+38.8%) | 25.29 (+74.9%) |
| deep | 50% | 16.08 | 21.80 (+35.6%) | 47.41 (+194.9%) |
| deep | 100% | 18.09 | 20.61 (+13.9%) | 74.05 (+309.3%) |
| diagnostic | 0% | 27.08 | 24.22 (-10.6%) | 24.40 (-9.9%) |
| diagnostic | 1% | 28.27 | 25.04 (-11.4%) | 25.03 (-11.5%) |
| diagnostic | 10% | 32.92 | 29.94 (-9.1%) | 34.63 (+5.2%) |
| diagnostic | 50% | 49.81 | 48.76 (-2.1%) | 56.98 (+14.4%) |
| diagnostic | 100% | 71.00 | 70.18 (-1.2%) | 85.89 (+21.0%) |
| record-early | 0% | 163.72 | 182.05 (+11.2%) | 183.06 (+11.8%) |
| record-early | 1% | 162.41 | 180.26 (+11.0%) | 182.70 (+12.5%) |
| record-early | 10% | 152.46 | 168.66 (+10.6%) | 175.56 (+15.2%) |
| record-early | 50% | 107.94 | 121.15 (+12.2%) | 146.89 (+36.1%) |
| record-early | 100% | 40.93 | 48.73 (+19.1%) | 101.11 (+147.1%) |
| record-late | 0% | 163.32 | 180.47 (+10.5%) | 181.95 (+11.4%) |
| record-late | 1% | 164.81 | 181.24 (+10.0%) | 191.86 (+16.4%) |
| record-late | 10% | 167.83 | 184.88 (+10.2%) | 199.13 (+18.7%) |
| record-late | 50% | 180.85 | 199.07 (+10.1%) | 229.80 (+27.1%) |
| record-late | 100% | 174.89 | 189.43 (+8.3%) | 260.58 (+49.0%) |
| array | 0% | 1230.78 | 1291.11 (+4.9%) | 1292.40 (+5.0%) |
| array | 1% | 1249.05 | 1319.14 (+5.6%) | 1318.43 (+5.6%) |
| array | 10% | 1253.73 | 1316.89 (+5.0%) | 1324.25 (+5.6%) |
| array | 50% | 1257.91 | 1321.06 (+5.0%) | 1355.62 (+7.8%) |
| array | 100% | 1255.06 | 1317.15 (+4.9%) | 1372.51 (+9.4%) |
| string | 0% | 66.53 | 68.25 (+2.6%) | 63.75 (-4.2%) |
| string | 1% | 66.88 | 69.56 (+4.0%) | 64.71 (-3.3%) |
| string | 10% | 68.08 | 70.41 (+3.4%) | 71.43 (+4.9%) |
| string | 50% | 73.73 | 76.40 (+3.6%) | 100.79 (+36.7%) |
| string | 100% | 76.60 | 75.01 (-2.1%) | 131.52 (+71.7%) |
| unknown | 0% | 87.90 | 96.68 (+10.0%) | 93.09 (+5.9%) |
| unknown | 1% | 86.15 | 95.41 (+10.8%) | 91.54 (+6.3%) |
| unknown | 10% | 86.77 | 96.28 (+11.0%) | 97.91 (+12.8%) |
| unknown | 50% | 92.48 | 101.65 (+9.9%) | 126.80 (+37.1%) |
| unknown | 100% | 85.33 | 95.65 (+12.1%) | 152.66 (+78.9%) |
| write-early | 0% | 1192.30 | 1216.62 (+2.0%) | 1237.37 (+3.8%) |
| write-early | 1% | 1214.97 | 1214.12 (-0.1%) | 1213.63 (-0.1%) |
| write-early | 10% | 1203.55 | 1100.85 (-8.5%) | 1107.28 (-8.0%) |
| write-early | 50% | 1213.97 | 620.93 (-48.9%) | 651.28 (-46.4%) |
| write-early | 100% | 1194.43 | 19.89 (-98.3%) | 78.40 (-93.4%) |
| write-late | 0% | 1218.55 | 1217.25 (-0.1%) | 1224.61 (+0.5%) |
| write-late | 1% | 1207.91 | 1227.64 (+1.6%) | 1234.67 (+2.2%) |
| write-late | 10% | 1223.61 | 1268.18 (+3.6%) | 1294.07 (+5.8%) |
| write-late | 50% | 1230.33 | 1238.85 (+0.7%) | 1253.00 (+1.8%) |
| write-late | 100% | 1201.42 | 1207.32 (+0.5%) | 1249.15 (+4.0%) |
| jsonlines | 0% | 4.64 | 6.63 (+43.0%) | 6.64 (+43.0%) |
| jsonlines | 1% | 4.65 | 6.67 (+43.4%) | 7.26 (+56.2%) |
| jsonlines | 10% | 6.14 | 7.32 (+19.2%) | 13.51 (+119.9%) |
| jsonlines | 50% | 5.83 | 9.59 (+64.4%) | 40.48 (+594.1%) |
| jsonlines | 100% | 4.41 | 12.07 (+173.8%) | 72.16 (+1537.1%) |

The corresponding throughput is `1000 / ns_per_op` million operations/second.
For example, 200 ns/op means 5 million operations/second. This counts requests
or JSONL lines, not successful requests only; frequencies must match when
comparing throughput.

### Existing focused benchmarks

Instruction totals from identical release builds and the same original
benchmark inputs. These are successful-input probes, complementary to the
failure-frequency matrix above.

| Probe | Baseline Ir | Code Ir (change) | Object Ir (change) |
| --- | ---: | ---: | ---: |
| read_arrays | 22,592,238 | 25,026,432 (+10.77%) | 25,026,425 (+10.77%) |
| read_canonical_fields | 72,079,220 | 74,324,413 (+3.11%) | 74,344,706 (+3.14%) |
| read_custom_enums | 103,011,667 | 117,414,103 (+13.98%) | 117,414,096 (+13.98%) |
| read_custom_fields | 36,695,626 | 39,298,878 (+7.09%) | 39,378,871 (+7.31%) |
| read_floats_fallback | 54,245,487 | 56,259,668 (+3.71%) | 56,259,665 (+3.71%) |
| read_floats_fast | 23,436,752 | 25,450,939 (+8.59%) | 25,450,932 (+8.59%) |
| read_integers | 23,703,726 | 24,520,613 (+3.45%) | 24,520,606 (+3.45%) |
| read_objects_known | 70,431,531 | 72,226,620 (+2.55%) | 72,326,613 (+2.69%) |
| read_open_fields | 204,482,969 | 209,284,041 (+2.35%) | 209,284,034 (+2.35%) |
| read_raw_values | 28,830,852 | 30,127,641 (+4.50%) | 30,447,634 (+5.61%) |
| read_sets | 23,245,873 | 24,232,770 (+4.25%) | 24,232,763 (+4.25%) |
| read_strings_escaped | 21,268,095 | 21,445,380 (+0.83%) | 21,425,377 (+0.74%) |
| read_strings_plain | 27,853,290 | 27,990,981 (+0.49%) | 27,990,974 (+0.49%) |
| read_tables | 13,443,027 | 13,688,723 (+1.83%) | 13,688,716 (+1.83%) |
| read_tuples | 22,749,039 | 24,045,931 (+5.70%) | 24,045,924 (+5.70%) |
| read_unknown_skip | 52,393,168 | 55,148,656 (+5.26%) | 55,688,649 (+6.29%) |
| write_integers | 35,481,211 | 36,481,193 (+2.82%) | 36,481,193 (+2.82%) |
| write_objects | 136,067,925 | 140,068,517 (+2.94%) | 140,068,517 (+2.94%) |
| write_raw | 27,754,165 | 29,357,150 (+5.78%) | 29,357,150 (+5.78%) |
| write_sets | 64,614,744 | 67,031,726 (+3.74%) | 67,031,726 (+3.74%) |
| write_small | 7,744,487 | 9,644,478 (+24.53%) | 9,644,478 (+24.53%) |
| write_strings | 119,916,592 | 121,357,553 (+1.20%) | 121,357,553 (+1.20%) |
| write_tables | 82,199,682 | 83,600,676 (+1.70%) | 83,600,676 (+1.70%) |

## Reproduce and inspect

Run from the code-exception worktree with the recorded compiler checkout on
PATH. Override `KROKI_BASELINE` / `KROKI_OBJECT` if relocating the worktrees.
`run.py` pins its child processes to the first allowed CPU. Do not run other
benchmarks or builds concurrently with the timing stage.

```sh
python3 comparison/run.py build
python3 comparison/run.py validate
python3 comparison/run.py counters
python3 comparison/run.py allocations
python3 comparison/run.py timings
python3 comparison/run_control.py
python3 comparison/refine_scalars.py
python3 comparison/summarize.py
```

The build stage records exact commands and source hashes. `comparison/build/`
is ignored. Allocation counters are injected only into generated C in their own
caches. The final source, baseline revision and local Result patch hashes are
recorded in `results/manifest.json`. Timing samples and all counter totals are
retained. Raw Cachegrind profiles are compressed as `.out.gz`; decompress one
before using cg_annotate or cg_diff. `results/profiles/` retains representative
function rankings and diffs. Probe logs show actual compiler/runtime failures.

To inspect isolation, use `git worktree list` and each branch's diff against
`90f5ada`. `/tmp` worktrees should be moved with `git worktree move` before a
system cleanup if long-term retention is needed. Their commits remain on the
named experiment branches.

## Decision

Keep Result for kroki's public API and the current sticky parser/writer state.
It fits per-value malformed-input handling, owns diagnostics without allocation,
and preserves the small customization surface. Neither code exceptions nor
exception objects earn a wholesale migration on the measured workloads and
current compiler behavior.

Choose code exceptions only when ordinary-value composition at an application
boundary is worth explicit effect annotations, noinline constraints and the
thread-local context rule. Choose an exception object when owning descriptive
context across layers is more important than cheap frequent failures. Its
allocation costs are modest when errors are genuinely rare and payload parsing
dominates, but the simpler ownership is purchased even when a consumer never
reads the message.

A boundary-only raising facade over the existing sticky implementation would
be a separate useful candidate if exception-style call sites become a concrete
requirement. It was not timed here, so no performance claim is made for it.
