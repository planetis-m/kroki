#!/usr/bin/env python3
"""Generate the reviewable report and a machine-readable comparison table."""
import csv
import json
from pathlib import Path
import statistics

HERE=Path(__file__).resolve().parent
P=HERE/'results'
SCENARIOS=['scalar','deep','diagnostic','record-early','record-late','array','string','unknown','write-early','write-late','jsonlines']
FREQUENCIES=[0,1,10,50,100]
MODES=['baseline','code','object']
manifest=json.loads((P/'manifest.json').read_text())
counters=json.loads((P/'counters.json').read_text())
allocations=json.loads((P/'allocations.json').read_text())
rows=[]
for scenario in SCENARIOS:
 for frequency in FREQUENCIES:
  file=P/f'timing-{scenario}-{frequency}.json'
  timing=json.loads(file.read_text()); n=timing['iterations']
  rev=P/f'timing-reverse-{scenario}-{frequency}.json'
  reverse=json.loads(rev.read_text()) if rev.exists() else None
  for r in timing['results']:
   mode=Path(r['command'].split()[0]).stem
   samples=r['times'][:]
   if reverse:samples+=next(x['times'] for x in reverse['results'] if x['command']==r['command'])
   median=statistics.median(samples)
   a=next(x for x in allocations if (x['scenario'],x['frequency'],x['mode'])==(scenario,frequency,mode))
   c=next(x for x in counters if (x['scenario'],x['frequency'],x['mode'])==(scenario,frequency,mode))
   rows.append(dict(scenario=scenario,error_percent=frequency,approach=mode,iterations=n,samples=len(samples),
     median_ns_per_op=median/n*1e9,million_ops_per_second=n/median/1e6,
     sample_cv_percent=statistics.stdev(samples)/statistics.mean(samples)*100,
     batch_min_seconds=min(samples),batch_max_seconds=max(samples),
     Ir=c['Ir'],Bc=c['Bc'],Bcm=c['Bcm'],Bi=c['Bi'],Bim=c['Bim'],counter_operations=c['n'],
     allocation_blocks_per_op=a['alloc_calls']/a['n'],freed_blocks_per_op=a['free_calls']/a['n'],
     allocated_bytes_per_op=a['alloc_requested_bytes']/a['n'],live_delta_bytes=a['live_delta_bytes']))
with (P/'comparison.csv').open('w') as f:
 w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n');w.writeheader();w.writerows(rows)
(P/'comparison.json').write_text(json.dumps(rows,indent=2)+'\n')

def row(s,f,m):return next(x for x in rows if (x['scenario'],x['error_percent'],x['approach'])==(s,f,m))
def latency(s,f):
 vals=[row(s,f,m)['median_ns_per_op'] for m in MODES]
 return f'| {s} | {f}% | {vals[0]:.2f} | {vals[1]:.2f} ({(vals[1]/vals[0]-1)*100:+.1f}%) | {vals[2]:.2f} ({(vals[2]/vals[0]-1)*100:+.1f}%) |'
def alloc(s,f):
 vals=[row(s,f,m) for m in MODES]
 return '| '+s+' | '+str(f)+'% | '+' | '.join(f"{x['allocation_blocks_per_op']:.2f} / {x['allocated_bytes_per_op']:.1f}" for x in vals)+' |'

def size(m):return manifest['sources'][m]['stripped_bytes']
representative=[('scalar',0),('scalar',100),('deep',10),('record-late',0),('record-late',1),('record-late',10),('record-late',100),('array',0),('string',100),('unknown',10),('write-early',100),('write-late',100),('jsonlines',10),('jsonlines',100),('diagnostic',100)]
text='''# Error-handling comparison for kroki / Nimony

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

'''
text+=f"""- Nimony `{manifest['nimony_version']}`, checkout `{manifest['nimony_commit']}`.
- Existing local `std/result` sink-parameter patch retained for **all** builds;
  exact diff and SHA-256 are recorded in `results/manifest.json`. No compiler or
  stdlib files were changed for this task.
- Intel Core Ultra 5 225H, Linux x86-64, CPU {manifest['pinned_cpu']} affinity;
  `{manifest['gcc']}`. Default atomicArc memory management and native allocator.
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

"""
text+='''Inputs are constructed before the measured allocation region. A deterministic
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
'''
text+='\n'.join(latency(s,f) for s,f in representative)+'\n\n'
text+='''Instruction counts and elapsed time answer different questions. Direct scalar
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
'''
text+='\n'.join(alloc(s,f) for s,f in [('scalar',0),('scalar',100),('diagnostic',100),('record-late',0),('record-late',100),('array',0),('string',100),('write-early',100),('write-late',100),('jsonlines',100)])+'\n\n'
text+='''Scalar object failures allocate one exception object plus message-construction
storage: three blocks total. Formatting on demand alone uses two blocks here.
All 165 allocation cases freed the same number of blocks they allocated and
returned to their initial live native-heap occupancy. This checks these
workloads; it is not a general proof about out-of-memory recovery or every
possible custom overload.

| Application harness | Stripped ELF bytes | GNU `size` text column |
| --- | ---: | ---: |
'''
for mode in MODES:
 size_text=int(manifest['sources'][mode]['size'].splitlines()[1].split()[0])
 text+=f'| {mode} | {size(mode):,} | {size_text:,} |\n'
text+='''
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
'''
control=json.loads((P/'control.json').read_text())
for c in control['rows']:
 s,f=c['scenario'],c['frequency']
 text+=f"| {s} | {f}% | {row(s,f,'baseline')['Ir']:,} | {c['Ir']:,} | {row(s,f,'code')['Ir']:,} | {row(s,f,'object')['Ir']:,} |\n"
text+='''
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
'''
text+='\n'.join(latency(s,f) for s in SCENARIOS for f in FREQUENCIES)+'\n\n'
text+='''The corresponding throughput is `1000 / ns_per_op` million operations/second.
For example, 200 ns/op means 5 million operations/second. This counts requests
or JSONL lines, not successful requests only; frequencies must match when
comparing throughput.

### Existing focused benchmarks

Instruction totals from identical release builds and the same original
benchmark inputs. These are successful-input probes, complementary to the
failure-frequency matrix above.

| Probe | Baseline Ir | Code Ir (change) | Object Ir (change) |
| --- | ---: | ---: | ---: |
'''
base={}
for line in (P/'focused-baseline.log').read_text().splitlines():
 parts=line.split()
 if len(parts)==4 and parts[0]!='name':
  try:base[parts[0]]=int(parts[2])
  except ValueError:pass
values={}
for m in ['code','object']:
 lines=json.loads((P/'focused-variant-counts.json').read_text())[m].splitlines()
 values[m]={a:int(b) for a,b in (x.split() for x in lines)}
assert len(base)==23,len(base)
for name,b in sorted(base.items()):
 c,o=values['code'][name],values['object'][name]
 text+=f'| {name} | {b:,} | {c:,} ({(c/b-1)*100:+.2f}%) | {o:,} ({(o/b-1)*100:+.2f}%) |\n'
text+='''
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
'''
(HERE/'REPORT.md').write_text(text)
print('wrote REPORT.md and',len(rows),'comparison rows')
