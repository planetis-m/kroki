#!/usr/bin/env python3
"""Summarize fresh measurements; never reuse historical numbers as fresh data."""
import csv
import json
from pathlib import Path
import statistics

HERE=Path(__file__).resolve().parent
P=HERE/'results'
OLD=HERE.parent/'results'
SCENARIOS=['scalar','deep','diagnostic','record-early','record-late','array','string','unknown','write-early','write-late','jsonlines']
FREQUENCIES=[0,1,10,50,100]
MODES=['baseline','code','object']
manifest=json.loads((P/'manifest.json').read_text())
counters=json.loads((P/'counters.json').read_text())
allocations=json.loads((P/'allocations.json').read_text())
oldrows=json.loads((OLD/'comparison.json').read_text())
rows=[]
for scenario in SCENARIOS:
 for frequency in FREQUENCIES:
  data=json.loads((P/f'timing-{scenario}-{frequency}.json').read_text())
  reverse=P/f'timing-reverse-{scenario}-{frequency}.json'
  reverse=json.loads(reverse.read_text()) if reverse.exists() else None
  for r in data['results']:
   mode=Path(r['command'].split()[0]).stem
   times=r['times'][:]
   if reverse:times+=next(x['times'] for x in reverse['results'] if x['command']==r['command'])
   median=statistics.median(times);n=data['iterations']
   a=next(x for x in allocations if (x['scenario'],x['frequency'],x['mode'])==(scenario,frequency,mode))
   c=next(x for x in counters if (x['scenario'],x['frequency'],x['mode'])==(scenario,frequency,mode))
   old=next(x for x in oldrows if (x['scenario'],x['error_percent'],x['approach'])==(scenario,frequency,mode))
   ns=median/n*1e9
   rows.append(dict(scenario=scenario,error_percent=frequency,approach=mode,iterations=n,samples=len(times),
      median_ns_per_op=ns,million_ops_per_second=n/median/1e6,
      sample_cv_percent=100*statistics.stdev(times)/statistics.mean(times),
      min_batch_seconds=min(times),max_batch_seconds=max(times),
      old_ns_per_op=old['median_ns_per_op'],latency_change_from_old_percent=100*(ns/old['median_ns_per_op']-1),
      Ir=c['Ir'],Bc=c['Bc'],Bcm=c['Bcm'],Bi=c['Bi'],Bim=c['Bim'],counter_n=c['n'],
      allocations_per_op=a['alloc_calls']/a['n'],requested_bytes_per_op=a['alloc_requested_bytes']/a['n'],
      freed_blocks_per_op=a['free_calls']/a['n'],live_delta_bytes=a['live_delta_bytes']))
with (P/'comparison.csv').open('w') as f:
 w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n');w.writeheader();w.writerows(rows)
(P/'comparison.json').write_text(json.dumps(rows,indent=2)+'\n')
def get(s,f,m):return next(x for x in rows if (x['scenario'],x['error_percent'],x['approach'])==(s,f,m))
def latency(s,f):
 v=[get(s,f,m)['median_ns_per_op'] for m in MODES]
 return f'| {s} | {f}% | {v[0]:.2f} | {v[1]:.2f} ({100*(v[1]/v[0]-1):+.1f}%) | {v[2]:.2f} ({100*(v[2]/v[0]-1):+.1f}%) |'
selected=[('scalar',0),('scalar',100),('deep',10),('record-late',0),('record-late',1),('record-late',10),('record-late',100),('array',0),('string',100),('unknown',10),('write-early',100),('write-late',100),('jsonlines',10),('jsonlines',100),('diagnostic',100)]
text=f'''# Fresh error-handling comparison — 2026-10-16

kroki is a typed JSON library for Nimony: it parses JSON directly into Nim
values and serializes Nim values into JSON. This benchmark compares how the
same library reports malformed input or a value JSON cannot represent.

- **Result** returns either the value or a small error containing its kind
  and byte position. This is kroki's existing approach.
- **Code exception** returns ordinary values on success and raises a standard
  error code on failure, with the detailed JSON diagnostic kept separately.
- **Exception object** raises an allocated object carrying the detailed code,
  byte position and readable message.

This is a fresh rebuild and rerun with Nimony `{manifest['nimony_commit']}`
({manifest['nimony_version']}). The original kroki baseline remains
`{manifest['baseline_commit']}` and is unchanged. Old data are retained in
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
  default atomicArc and native allocator. CPU {manifest['pinned_cpu']} affinity.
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
'''
text+='\n'.join(latency(s,f) for s,f in selected)+'\n\n'
text+='''The early-writer result includes a control-flow benefit: exceptions stop at the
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
'''
for s,f in [('scalar',0),('scalar',100),('deep',10),('record-late',0),('record-late',10),('array',0),('write-early',100),('write-late',100),('jsonlines',100)]:
 text+='| '+s+' | '+str(f)+'% | '+' | '.join(f"{get(s,f,m)['old_ns_per_op']:.2f} → {get(s,f,m)['median_ns_per_op']:.2f}" for m in MODES)+' |\n'
text+='''
## Throughput

Million operations/second, for the same representative inputs and frequencies.
A higher value is better. Results are inclusive of failures.

| Workload | Errors | Result Mops/s | Code Mops/s | Object Mops/s |
| --- | ---: | ---: | ---: | ---: |
'''
for s,f in [('scalar',0),('scalar',100),('record-late',0),('record-late',10),('array',0),('write-early',100),('write-late',100),('jsonlines',10)]:
 text+='| '+s+' | '+str(f)+'% | '+' | '.join(f"{get(s,f,m)['million_ops_per_second']:.2f}" for m in MODES)+' |\n'
text+='''
## Allocation and size

Blocks / requested bytes per operation. Reallocation counts as a new block
when it obtains one; in-place growth does not.

| Workload | Errors | Result | Code | Object |
| --- | ---: | ---: | ---: | ---: |
'''
for s,f in [('scalar',0),('scalar',100),('diagnostic',100),('record-late',0),('record-late',100),('array',0),('string',100),('write-early',100),('write-late',100),('jsonlines',100)]:
 text+='| '+s+' | '+str(f)+'% | '+' | '.join(f"{get(s,f,m)['allocations_per_op']:.2f} / {get(s,f,m)['requested_bytes_per_op']:.1f}" for m in MODES)+' |\n'
assert all(x['live_delta_bytes']==0 and x['allocations_per_op']==x['freed_blocks_per_op'] for x in rows)
text+='''
All measured allocation cases returned to their initial live native-heap
occupancy and freed as many blocks as they allocated. Scalar object failures
still use three blocks, 141 requested bytes: the exception plus message
construction. When callers request text from every failure (`diagnostic`),
Result and code exceptions also format it and use two blocks. This is not an
exhaustive memory-safety or allocation-refusal test.

| Approach | Stripped ELF bytes | Previous bytes | GNU size text |
| --- | ---: | ---: | ---: |
'''
oldmanifest=json.loads((OLD/'manifest.json').read_text())
for m in MODES:
 src=manifest['sources'][m]
 text+=f"| {m} | {src['stripped_bytes']:,} | {oldmanifest['sources'][m]['stripped_bytes']:,} | {int(src['size'].splitlines()[1].split()[0]):,} |\n"
text+='''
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
'''
text+='\n'.join(latency(s,f) for s in SCENARIOS for f in FREQUENCIES)+'\n\n'
text+='''## Instruction counts for the original focused benchmarks

These successful-input probes complement the failure matrix. Parentheses are
instruction-count changes relative to the current Result baseline.

| Probe | Result Ir | Code Ir | Object Ir |
| --- | ---: | ---: | ---: |
'''
focused={}
for m in MODES:
 focused[m]={}
 for line in (P/f'focused-{m}.log').read_text().splitlines():
  a=line.split()
  if len(a)==4 and a[0]!='name':
   try:focused[m][a[0]]=int(a[2])
   except ValueError:pass
 assert len(focused[m])==23,(m,len(focused[m]))
for name,b in sorted(focused['baseline'].items()):
 c,o=focused['code'][name],focused['object'][name]
 text+=f'| {name} | {b:,} | {c:,} ({100*(c/b-1):+.2f}%) | {o:,} ({100*(o/b-1):+.2f}%) |\n'
text+='''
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
'''
(HERE/'REPORT.md').write_text(text)
print('wrote fresh report and',len(rows),'comparison rows')
