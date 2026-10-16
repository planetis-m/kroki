# Fresh error-handling comparison — 2026-10-16

kroki is a typed JSON library for Nimony: it parses JSON directly into Nim
values and serializes Nim values into JSON. This benchmark compares how the
same library reports malformed input or a value JSON cannot represent.

- **Result** returns either the value or a small error containing its kind
  and byte position. This is kroki's existing approach.
- **Code exception** returns ordinary values on success and raises a standard
  error code on failure, with the detailed JSON diagnostic kept separately.
- **Exception object** raises an allocated object carrying the detailed code,
  byte position and readable message.

This is a fresh rebuild and rerun with Nimony `470692f7164e10e27daa2385f279629d53038593`
(0.6.3 [linux; amd64]). The original kroki baseline remains
`90f5ada28939e512a4d572ba72e53352bd644426` and is unchanged. Old data are retained in
`../results/` and the original `../REPORT.md`; this report uses only the new
`results/` directory for current measurements.

## What changed before measurement

The old custom-enum exception variant no longer compiles. Nimony commit
`159960c3` deliberately restricts raised types to `ErrorCode` or a `ref` object.
The rejection is reproduced in `results/probe-old-typed.log`. Consequently:

- **Result**: unchanged `Result[T, JsonError]` baseline, rebuilt against the
  current stdlib. The old local sink-parameter patch is now upstream; this
  Nimony checkout has no local changes.
- **Code exception**: `JsonErrorCode` now aliases the supported system
  `ErrorCode`. Parsing raises `SyntaxError`, writing raises `ValueError`;
  the exact JSON kind and byte position still live in `lastJsonError` and are
  copied by the handler. No Result is used in the library.
- **Exception object**: the same `ref object of Exception`, containing
  `code: JsonErrorKind`, `pos`, and descriptive `msg`. No Result in the library.

The old inliner failure probe now passes with ErrorCode. Both prototypes remove
all the added noinline workaround annotations and restore the baseline's inline
choices. The baseline's own noinline error helpers remain. The intentional
noinline recursion in the shared deep-propagation benchmark remains identical
across approaches. Both complete variant test suites pass without the workaround.

This is a comparison of supported current implementations. Changes versus the
old run combine compiler/stdlib changes, removal of the workaround, and the
code variant's required API adaptation; they must not all be attributed to a
single compiler optimization. The old exact domain-enum variant has no current
runtime result because it fails semantic checking.

## Method

- Same 11 workload inputs and 0%, 1%, 10%, 50%, 100% failure distributions:
  55 cases and 165 approach/case measurements.
- Identical C-backend release flags (`-d:release`, gcc `-O3 -g`), checks on,
  default atomicArc and native allocator. CPU 0 affinity.
  Machine, tool versions, exact build commands and source hashes are recorded
  in `results/manifest.json`.
- Cachegrind `--cache-sim=no --branch-sim=yes`, 2,000 operations per case,
  with representative success and failure cases repeated independently.
  Raw counts include startup, input preparation, and output; tiny scalar
  counts have a substantial fixed component.
- Hyperfine: three warmups, ten runs per command, all approaches together.
  Close results are repeated in reverse order. Forward and reverse samples
  are combined when present. Batch sizes are calibrated from 100,000
  operations; scalar extremes receive longer batches in both orders.
- Latency means median batch time divided by operation count. Throughput is
  requests/second or nonempty JSONL lines/second, including failed requests.
  This is amortized serial latency, not request-level p95/p99. Small timing
  changes within a few percent or the recorded spread remain inconclusive.
- Allocation-only builds instrument rawAlloc/rawDealloc in generated C.
  Timed and Cachegrind builds have no allocation instrumentation. Counts are
  native block events and requested bytes before rounding, not OS malloc
  calls, RSS, or page traffic. Input construction is outside that region.

## Current representative results

Median ns/operation. Percentages are changes from the **current** Result
baseline; positive is slower. Throughput for every row is retained in CSV/JSON.

| Workload | Errors | Result | Code exception | Exception object |
| --- | ---: | ---: | ---: | ---: |
| scalar | 0% | 14.35 | 11.89 (-17.1%) | 12.03 (-16.2%) |
| scalar | 100% | 19.18 | 15.61 (-18.6%) | 72.66 (+278.8%) |
| deep | 10% | 14.99 | 20.00 (+33.4%) | 25.09 (+67.4%) |
| record-late | 0% | 174.85 | 182.75 (+4.5%) | 187.04 (+7.0%) |
| record-late | 1% | 175.28 | 184.10 (+5.0%) | 197.11 (+12.5%) |
| record-late | 10% | 178.45 | 186.61 (+4.6%) | 206.38 (+15.7%) |
| record-late | 100% | 186.01 | 188.52 (+1.3%) | 269.54 (+44.9%) |
| array | 0% | 1300.18 | 1315.70 (+1.2%) | 1312.51 (+0.9%) |
| string | 100% | 76.40 | 69.34 (-9.2%) | 124.08 (+62.4%) |
| unknown | 10% | 89.58 | 94.78 (+5.8%) | 98.08 (+9.5%) |
| write-early | 100% | 1226.86 | 21.68 (-98.2%) | 82.56 (-93.3%) |
| write-late | 100% | 1229.24 | 1222.53 (-0.5%) | 1274.78 (+3.7%) |
| jsonlines | 10% | 6.33 | 6.26 (-1.0%) | 12.36 (+95.3%) |
| jsonlines | 100% | 3.91 | 10.04 (+156.9%) | 72.00 (+1742.8%) |
| diagnostic | 100% | 73.49 | 70.68 (-3.8%) | 88.00 (+19.7%) |

The early-writer result includes a control-flow benefit: exceptions stop at the
first NaN; the unchanged baseline finishes traversing/writing the remaining 63
floats before returning its stored error. It is avoided work, not evidence that
throwing is intrinsically cheaper. The late-NaN workload removes most of that
advantage. Likewise, the deep Result forwarding chain can be optimized
differently from checked exception propagation.

## Previous run versus this run

Each cell is old → new median ns/operation. The code-exception column has the
required enum-to-ErrorCode adaptation described above; these are not pure
compiler-only deltas. The machine is shared and timing noise also contributes.

| Workload | Errors | Result old → new | Code old → new | Object old → new |
| --- | ---: | ---: | ---: | ---: |
| scalar | 0% | 13.54 → 14.35 | 12.56 → 11.89 | 12.70 → 12.03 |
| scalar | 100% | 18.41 → 19.18 | 18.16 → 15.61 | 73.52 → 72.66 |
| deep | 10% | 14.46 → 14.99 | 20.07 → 20.00 | 25.29 → 25.09 |
| record-late | 0% | 163.32 → 174.85 | 180.47 → 182.75 | 181.95 → 187.04 |
| record-late | 10% | 167.83 → 178.45 | 184.88 → 186.61 | 199.13 → 206.38 |
| array | 0% | 1230.78 → 1300.18 | 1291.11 → 1315.70 | 1292.40 → 1312.51 |
| write-early | 100% | 1194.43 → 1226.86 | 19.89 → 21.68 | 78.40 → 82.56 |
| write-late | 100% | 1201.42 → 1229.24 | 1207.32 → 1222.53 | 1249.15 → 1274.78 |
| jsonlines | 100% | 4.41 → 3.91 | 12.07 → 10.04 | 72.16 → 72.00 |

## Throughput

Million operations/second, for the same representative inputs and frequencies.
A higher value is better. Results are inclusive of failures.

| Workload | Errors | Result Mops/s | Code Mops/s | Object Mops/s |
| --- | ---: | ---: | ---: | ---: |
| scalar | 0% | 69.69 | 84.11 | 83.13 |
| scalar | 100% | 52.14 | 64.05 | 13.76 |
| record-late | 0% | 5.72 | 5.47 | 5.35 |
| record-late | 10% | 5.60 | 5.36 | 4.85 |
| array | 0% | 0.77 | 0.76 | 0.76 |
| write-early | 100% | 0.82 | 46.14 | 12.11 |
| write-late | 100% | 0.81 | 0.82 | 0.78 |
| jsonlines | 10% | 158.04 | 159.71 | 80.90 |

## Allocation and size

Blocks / requested bytes per operation. Reallocation counts as a new block
when it obtains one; in-place growth does not.

| Workload | Errors | Result | Code | Object |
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

All measured allocation cases returned to their initial live native-heap
occupancy and freed as many blocks as they allocated. Scalar object failures
still use three blocks, 141 requested bytes: the exception plus message
construction. When callers request text from every failure (`diagnostic`),
Result and code exceptions also format it and use two blocks. This is not an
exhaustive memory-safety or allocation-refusal test.

| Approach | Stripped ELF bytes | Previous bytes | GNU size text |
| --- | ---: | ---: | ---: |
| baseline | 121,592 | 121,592 | 116,431 |
| code | 129,784 | 129,784 | 120,543 |
| object | 133,880 | 133,880 | 123,871 |

Sizes are complete benchmark executables with all specializations, not standalone
kroki library sizes.

## Ergonomics and maintainability now

| Concern | Result | Code exception | Exception object |
| --- | --- | --- | --- |
| Success composition | Explicit match/unpack | Plain values inside try/raising routine | Plain values inside try/raising routine |
| Detailed error ownership | Value owns kind and position | Standard code plus thread-local diagnostic; copy before nested failures | Owned code, position and message |
| Domain type precision | `JsonErrorKind` inside `JsonError` | Raised channel is standard ErrorCode; detailed kind is separate | Field remains JsonErrorKind |
| Frequent bad records | Per-item Result fits naturally | Callback needed to resume JSON Lines | Same callback needed |
| Workaround burden | None added | Old noinline workaround removed | Old noinline workaround removed |
| Propagation | Sticky state, one Result at boundary | Checked raises across call chain | Checked raises across call chain |
| Text cost | Only when requested | Only when requested | Constructed on every failure |

The newer compiler improves maintainability: the lost-error inliner reproducer
passes, and unsupported plain-object/domain-enum raises are rejected during
semantic checking instead of producing invalid C or truncated codes. Exception
family mismatches are also checked at calls. A small old generic typed-handler
probe now requires an explicitly initialized Result before its try; initializing
it to an Err produces a passing smoke test. These probe sources and outputs are
retained separately from the timed workloads.

JSON Lines still requires the previously documented callback adaptation in
exception variants. A raise escaping an iterator ends it. Native tests check
continuation, event order, absolute byte positions and that exceptions from a
consumer's loop body are not mistaken for decoding failures.

## Validation

- Unchanged baseline: all 28 original debug/release/danger/ASan configurations.
- Code and object variants: all 36 configurations each, including native
  exception tests and original README coverage through test-only adapters.
- All 55 workload checksums, success counts, failure counts agree among all
  three approaches in both regular and allocation-probe builds.
- The 23 original focused benchmarks were rebuilt and run for each approach;
  their current instruction totals are below. No baseline source or committed
  benchmark counts were changed.
- Source hashes in the manifest identify the actual measured implementations.
  ASan retains the project's existing limitation: native pool cells are not
  fully instrumented individually.

## All failure frequencies

| Workload | Errors | Result ns/op | Code ns/op (change) | Object ns/op (change) |
| --- | ---: | ---: | ---: | ---: |
| scalar | 0% | 14.35 | 11.89 (-17.1%) | 12.03 (-16.2%) |
| scalar | 1% | 13.38 | 10.94 (-18.3%) | 11.62 (-13.2%) |
| scalar | 10% | 14.07 | 11.81 (-16.1%) | 17.22 (+22.4%) |
| scalar | 50% | 15.76 | 13.01 (-17.4%) | 41.09 (+160.8%) |
| scalar | 100% | 19.18 | 15.61 (-18.6%) | 72.66 (+278.8%) |
| deep | 0% | 14.13 | 18.67 (+32.2%) | 19.41 (+37.4%) |
| deep | 1% | 14.08 | 18.94 (+34.5%) | 20.19 (+43.4%) |
| deep | 10% | 14.99 | 20.00 (+33.4%) | 25.09 (+67.4%) |
| deep | 50% | 16.79 | 21.73 (+29.4%) | 46.41 (+176.4%) |
| deep | 100% | 19.01 | 19.91 (+4.7%) | 73.65 (+287.4%) |
| diagnostic | 0% | 28.59 | 23.07 (-19.3%) | 23.72 (-17.1%) |
| diagnostic | 1% | 29.13 | 23.47 (-19.4%) | 23.56 (-19.1%) |
| diagnostic | 10% | 33.27 | 28.49 (-14.4%) | 29.99 (-9.9%) |
| diagnostic | 50% | 51.05 | 46.77 (-8.4%) | 54.73 (+7.2%) |
| diagnostic | 100% | 73.49 | 70.68 (-3.8%) | 88.00 (+19.7%) |
| record-early | 0% | 174.15 | 181.51 (+4.2%) | 184.16 (+5.7%) |
| record-early | 1% | 173.43 | 181.06 (+4.4%) | 184.43 (+6.3%) |
| record-early | 10% | 164.77 | 170.91 (+3.7%) | 179.66 (+9.0%) |
| record-early | 50% | 116.56 | 118.00 (+1.2%) | 151.60 (+30.1%) |
| record-early | 100% | 44.14 | 43.91 (-0.5%) | 102.31 (+131.8%) |
| record-late | 0% | 174.85 | 182.75 (+4.5%) | 187.04 (+7.0%) |
| record-late | 1% | 175.28 | 184.10 (+5.0%) | 197.11 (+12.5%) |
| record-late | 10% | 178.45 | 186.61 (+4.6%) | 206.38 (+15.7%) |
| record-late | 50% | 194.07 | 204.51 (+5.4%) | 240.77 (+24.1%) |
| record-late | 100% | 186.01 | 188.52 (+1.3%) | 269.54 (+44.9%) |
| array | 0% | 1300.18 | 1315.70 (+1.2%) | 1312.51 (+0.9%) |
| array | 1% | 1289.77 | 1307.57 (+1.4%) | 1307.13 (+1.3%) |
| array | 10% | 1288.45 | 1306.44 (+1.4%) | 1315.82 (+2.1%) |
| array | 50% | 1295.28 | 1310.22 (+1.2%) | 1338.79 (+3.4%) |
| array | 100% | 1284.94 | 1302.21 (+1.3%) | 1362.55 (+6.0%) |
| string | 0% | 68.58 | 67.52 (-1.5%) | 66.08 (-3.6%) |
| string | 1% | 68.80 | 67.85 (-1.4%) | 66.94 (-2.7%) |
| string | 10% | 70.84 | 69.46 (-1.9%) | 72.84 (+2.8%) |
| string | 50% | 77.18 | 72.93 (-5.5%) | 97.02 (+25.7%) |
| string | 100% | 76.40 | 69.34 (-9.2%) | 124.08 (+62.4%) |
| unknown | 0% | 87.57 | 92.10 (+5.2%) | 90.36 (+3.2%) |
| unknown | 1% | 88.01 | 92.61 (+5.2%) | 91.38 (+3.8%) |
| unknown | 10% | 89.58 | 94.78 (+5.8%) | 98.08 (+9.5%) |
| unknown | 50% | 96.08 | 101.01 (+5.1%) | 127.26 (+32.5%) |
| unknown | 100% | 89.20 | 95.80 (+7.4%) | 155.64 (+74.5%) |
| write-early | 0% | 1240.88 | 1252.52 (+0.9%) | 1242.35 (+0.1%) |
| write-early | 1% | 1256.59 | 1235.41 (-1.7%) | 1229.19 (-2.2%) |
| write-early | 10% | 1251.02 | 1115.39 (-10.8%) | 1129.36 (-9.7%) |
| write-early | 50% | 1266.32 | 628.67 (-50.4%) | 661.79 (-47.7%) |
| write-early | 100% | 1226.86 | 21.68 (-98.2%) | 82.56 (-93.3%) |
| write-late | 0% | 1242.29 | 1242.13 (-0.0%) | 1235.35 (-0.6%) |
| write-late | 1% | 1235.43 | 1233.30 (-0.2%) | 1239.10 (+0.3%) |
| write-late | 10% | 1232.72 | 1235.87 (+0.3%) | 1251.30 (+1.5%) |
| write-late | 50% | 1235.53 | 1232.04 (-0.3%) | 1268.76 (+2.7%) |
| write-late | 100% | 1229.24 | 1222.53 (-0.5%) | 1274.78 (+3.7%) |
| jsonlines | 0% | 4.77 | 4.97 (+4.3%) | 4.89 (+2.5%) |
| jsonlines | 1% | 4.77 | 4.98 (+4.4%) | 5.50 (+15.5%) |
| jsonlines | 10% | 6.33 | 6.26 (-1.0%) | 12.36 (+95.3%) |
| jsonlines | 50% | 6.03 | 7.39 (+22.6%) | 39.39 (+553.7%) |
| jsonlines | 100% | 3.91 | 10.04 (+156.9%) | 72.00 (+1742.8%) |

## Instruction counts for the original focused benchmarks

These successful-input probes complement the failure matrix. Parentheses are
instruction-count changes relative to the current Result baseline.

| Probe | Result Ir | Code Ir | Object Ir |
| --- | ---: | ---: | ---: |
| read_arrays | 22,592,555 | 23,822,755 (+5.45%) | 23,822,748 (+5.45%) |
| read_canonical_fields | 72,079,531 | 73,881,426 (+2.50%) | 73,981,519 (+2.64%) |
| read_custom_enums | 103,011,984 | 107,812,110 (+4.66%) | 107,812,093 (+4.66%) |
| read_custom_fields | 36,695,957 | 37,655,751 (+2.62%) | 37,775,744 (+2.94%) |
| read_floats_fallback | 54,345,784 | 54,854,680 (+0.94%) | 54,854,673 (+0.94%) |
| read_floats_fast | 23,737,055 | 24,245,951 (+2.14%) | 24,245,944 (+2.14%) |
| read_integers | 23,704,039 | 24,115,642 (+1.74%) | 24,115,640 (+1.74%) |
| read_objects_known | 70,431,862 | 71,544,139 (+1.58%) | 71,664,032 (+1.75%) |
| read_open_fields | 204,483,272 | 206,083,203 (+0.78%) | 206,483,196 (+0.98%) |
| read_raw_values | 28,831,165 | 30,469,672 (+5.68%) | 30,469,655 (+5.68%) |
| read_sets | 23,246,190 | 23,929,488 (+2.94%) | 23,929,481 (+2.94%) |
| read_strings_escaped | 21,268,392 | 21,367,387 (+0.47%) | 21,347,280 (+0.37%) |
| read_strings_plain | 27,853,621 | 27,892,516 (+0.14%) | 27,852,409 (-0.00%) |
| read_tables | 13,443,344 | 13,604,258 (+1.20%) | 13,624,251 (+1.35%) |
| read_tuples | 22,749,356 | 23,207,956 (+2.02%) | 23,187,849 (+1.93%) |
| read_unknown_skip | 52,393,485 | 55,529,618 (+5.99%) | 55,689,701 (+6.29%) |
| write_integers | 35,481,538 | 35,474,539 (-0.02%) | 35,474,530 (-0.02%) |
| write_objects | 136,068,238 | 136,067,838 (-0.00%) | 136,067,844 (-0.00%) |
| write_raw | 27,754,482 | 27,519,469 (-0.85%) | 27,519,469 (-0.85%) |
| write_sets | 64,615,075 | 64,608,066 (-0.01%) | 64,599,066 (-0.02%) |
| write_small | 7,744,804 | 7,544,794 (-2.58%) | 7,544,794 (-2.58%) |
| write_strings | 119,916,905 | 119,914,674 (-0.00%) | 119,914,680 (-0.00%) |
| write_tables | 82,199,985 | 82,192,983 (-0.01%) | 82,192,979 (-0.01%) |

## Interpretation and recommendation

The updated compiler makes code exceptions a stronger option. In these current
measurements they are about 17% faster for valid integers and 19% faster for
malformed integers. The successful-record gap has narrowed from roughly 10%
to 4.5% relative to the corresponding Result baseline. Differences around 1%
in the array and late-writer timings are inconclusive. Eight-layer propagation
and frequent malformed JSON Lines still favor Result. There is no universal
performance winner.

I would keep Result as kroki's default public API: callers receive a complete,
self-contained diagnostic, and per-record failure handling fits naturally.
This recommendation no longer depends on the old compiler inlining bug; that
workaround has been removed. Code exceptions are now a reasonable choice when
ordinary-value composition is more valuable than the thread-local diagnostic
rule. Exception objects offer the clearest owned context across layers, but
are better suited to rare failures than to frequently invalid input because
message construction and allocation remain measurable costs.

## Reproduce

In `/home/ageralis/Projects/kroki-error-comparison/code`, with the recorded Nimony checkout on PATH:

```sh
python3 comparison/run.py build
python3 comparison/run.py validate
python3 comparison/run.py counters
python3 comparison/run.py allocations
python3 comparison/run.py timings
python3 comparison/refine_scalars.py
python3 comparison/rerun-2026-10-16/summarize.py
```

The worktrees were moved after measurement. Original absolute `/tmp` paths
in raw records are retained as provenance; current build paths are resolved
from the relocated worktrees.

The default run directory is this dated run; `KROKI_RUN_DIR` overrides it.
Run the timing stage without concurrent builds or profiler runs. Full raw
samples, counters, allocation data, probe output and test logs are retained in
`results/`. Raw Cachegrind files are compressed as `.out.gz`; decompress before
cg_annotate. The original measurements remain in the parent comparison folder.

The two experiment branches remain isolated and nothing is merged into master.
