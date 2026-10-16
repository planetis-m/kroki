#!/usr/bin/env python3
"""Reproduce the three-way comparison without modifying the baseline checkout."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shlex
import statistics
import subprocess
import time

HERE=Path(__file__).resolve().parent
RUN_DIR=Path(os.environ.get('KROKI_RUN_DIR',str(HERE/'rerun-2026-10-16')))
RESULTS=RUN_DIR/'results'
BUILD=RUN_DIR/'build'
BASELINE=Path(os.environ.get('KROKI_BASELINE','/home/ageralis/Projects/kroki'))
ROOTS={'baseline': BASELINE, 'code': HERE.parent, 'object': Path(os.environ.get('KROKI_OBJECT',str(HERE.parent.parent/'object')))}
SCENARIOS=['scalar','deep','diagnostic','record-early','record-late','array','string','unknown','write-early','write-late','jsonlines']
FREQUENCIES=[0,1,10,50,100]
COUNTER_N=2000
MODES=list(ROOTS)
CPU=min(os.sched_getaffinity(0))

def run(args, **kw):
    return subprocess.run([str(a) for a in args],check=True,text=True,capture_output=True,**kw)

def command(mode,scenario,frequency,n,alloc=False):
    binary=BUILD/(mode+('-alloc' if alloc else '')+'.exe')
    return [binary,scenario,str(frequency),str(n)]

def build():
    BUILD.mkdir(exist_ok=True)
    metadata={'baseline_commit':run(['git','-C',BASELINE,'rev-parse','HEAD']).stdout.strip(),
              'nimony_commit':run(['git','-C',BASELINE.parent/'nimony','rev-parse','HEAD']).stdout.strip(),
              'nimony_version':(lambda r:(r.stdout+r.stderr).strip())(run(['nimony','--version'])),
              'gcc':run(['gcc','--version']).stdout.splitlines()[0],
              'uname':run(['uname','-a']).stdout.strip(),
              'cpu':run(['lscpu']).stdout, 'pinned_cpu':CPU,
              'memory_manager':'default atomicArc', 'allocator':'default native',
              'date_utc':time.strftime('%Y-%m-%dT%H:%M:%SZ',time.gmtime()),
              'counter_iterations':COUNTER_N,'commands':[], 'sources':{},
              'nimony_dirty':run(['git','-C',BASELINE.parent/'nimony','status','--short']).stdout,
              'workload_sha256':hashlib.sha256((HERE/'workload.nim').read_bytes()).hexdigest(),
              'result_sha256':hashlib.sha256((BASELINE.parent/'nimony/lib/std/result.nim').read_bytes()).hexdigest()}
    for mode,root in ROOTS.items():
        metadata['sources'][mode]={'path':str(root),'sha256':hashlib.sha256((root/'src/kroki.nim').read_bytes()).hexdigest()}
        for alloc in [False,True]:
            name=mode+('-alloc' if alloc else '')
            args=['nimony','c','--ff','-d:release','--path:'+str(root/'src'),'--nimcache:'+str(BUILD/name),
                  '--out:'+str(BUILD/(name+'.exe')),'--cc:'+str(HERE/('alloc-gcc' if alloc else 'profile-gcc'))]
            if mode!='baseline':args+=['-d:'+mode+'Exceptions']
            if alloc:args+=['-d:allocationProbe']
            args+=[HERE/'workload.nim']
            print('build',name,flush=True)
            metadata['commands'].append([str(a) for a in args])
            try:r=run(args)
            except subprocess.CalledProcessError as e:
                print(e.stdout,e.stderr,flush=True); raise
            (RESULTS/('build-'+name+'.log')).write_text(r.stdout+r.stderr)
        binary=BUILD/(mode+'.exe')
        run(['strip','-o',BUILD/(mode+'-stripped.exe'),binary])
        metadata['sources'][mode]['binary_bytes']=binary.stat().st_size
        metadata['sources'][mode]['stripped_bytes']=(BUILD/(mode+'-stripped.exe')).stat().st_size
        metadata['sources'][mode]['size']=run(['size',binary]).stdout
    (RESULTS/'manifest.json').write_text(json.dumps(metadata,indent=2)+'\n')

def validate():
    checks=[]
    for scenario in SCENARIOS:
        for frequency in FREQUENCIES:
            expected=None
            for mode in MODES:
                ordinary=run(command(mode,scenario,frequency,COUNTER_N)).stdout.strip()
                metrics=run(command(mode,scenario,frequency,COUNTER_N,True)).stdout.split()
                assert ordinary==' '.join(metrics[:3]),(mode,scenario,frequency,ordinary,metrics)
                if expected is None:expected=ordinary
                assert ordinary==expected,(mode,scenario,frequency,ordinary,expected)
            checks.append({'scenario':scenario,'frequency':frequency,'output':expected})
        print('validated',scenario,flush=True)
    (RESULTS/'validation.json').write_text(json.dumps(checks,indent=2)+'\n')

def counters():
    data=[]
    for scenario in SCENARIOS:
        for frequency in FREQUENCIES:
            for mode in MODES:
                filename=RESULTS/f'cachegrind-{scenario}-{frequency}-{mode}.out'
                r=run(['valgrind','--tool=cachegrind','--cache-sim=no','--branch-sim=yes',
                       '--cachegrind-out-file='+str(filename),*command(mode,scenario,frequency,COUNTER_N)])
                assert len(r.stdout.split())==3,r.stdout
                raw=filename.read_text()
                events=re.search(r'^events: (.*)$',raw,re.M)[1].split()
                values=list(map(int,re.search(r'^summary: (.*)$',raw,re.M)[1].split()))
                row={'scenario':scenario,'frequency':frequency,'mode':mode,'n':COUNTER_N,**dict(zip(events,values))}
                data.append(row)
            print('counters',scenario,frequency,flush=True)
            (RESULTS/'counters.json').write_text(json.dumps(data,indent=2)+'\n')
    # An independent second observation of representative success/failure paths.
    repeats=[]
    for scenario,frequency in [('scalar',0),('scalar',100),('record-late',10),('write-late',100)]:
        for mode in MODES:
            file=RESULTS/f'repeat-{scenario}-{frequency}-{mode}.out'
            run(['valgrind','--tool=cachegrind','--cache-sim=no','--branch-sim=yes',
                 '--cachegrind-out-file='+str(file),*command(mode,scenario,frequency,COUNTER_N)])
            ir=int(re.search(r'^summary: (\d+)',file.read_text(),re.M)[1])
            before=next(r['Ir'] for r in data if r['scenario']==scenario and r['frequency']==frequency and r['mode']==mode)
            repeats.append({'scenario':scenario,'frequency':frequency,'mode':mode,'before':before,'repeat':ir,'difference':ir-before})
    (RESULTS/'counter-repeats.json').write_text(json.dumps(repeats,indent=2)+'\n')

def allocations():
    data=[]
    for scenario in SCENARIOS:
        for frequency in FREQUENCIES:
            for mode in MODES:
                output=list(map(int,run(command(mode,scenario,frequency,COUNTER_N,True)).stdout.split()))
                assert len(output)==7,output
                data.append(dict(zip(['checksum','successes','errors','alloc_calls','free_calls','alloc_requested_bytes','live_delta_bytes'],output),scenario=scenario,frequency=frequency,mode=mode,n=COUNTER_N))
    (RESULTS/'allocations.json').write_text(json.dumps(data,indent=2)+'\n')
    print('allocation probes complete',flush=True)

def timings():
    for scenario in SCENARIOS:
        for frequency in FREQUENCIES:
            # Same iteration count for the three modes in a comparison. Aim for
            # >=150 ms per baseline sample, minimizing startup and timer noise.
            n=100000
            start=time.perf_counter();run(command('baseline',scenario,frequency,n));elapsed=time.perf_counter()-start
            n=max(10000,min(30000000,int(n*0.12/max(elapsed,0.00001))))
            n=((n+99)//100)*100
            file=RESULTS/f'timing-{scenario}-{frequency}.json'
            commands=[shlex.join(map(str,command(mode,scenario,frequency,n))) for mode in MODES]
            run(['hyperfine','--warmup','3','--runs','10','--export-json',file,*commands])
            data=json.loads(file.read_text());data['iterations']=n
            # Reverse order when the nearest pair of medians is within 3 SD.
            rs=data['results']
            close=any(abs(a['median']-b['median']) < 3*max(a['stddev'],b['stddev']) for i,a in enumerate(rs) for b in rs[i+1:])
            if close:
                reverse=RESULTS/f'timing-reverse-{scenario}-{frequency}.json'
                run(['hyperfine','--warmup','3','--runs','10','--export-json',reverse,*reversed(commands)])
                rev=json.loads(reverse.read_text());rev['iterations']=n
                reverse.write_text(json.dumps(rev,indent=2)+'\n')
            file.write_text(json.dumps(data,indent=2)+'\n')
            print('timing',scenario,frequency,'n='+str(n), 'reverse='+str(close),flush=True)

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('stage',choices=['build','validate','counters','allocations','timings','all'])
    args=parser.parse_args()
    RESULTS.mkdir(exist_ok=True)
    os.sched_setaffinity(0,{CPU})
    for name,fn in [('build',build),('validate',validate),('counters',counters),('allocations',allocations),('timings',timings)]:
        if args.stage in (name,'all'):fn()
