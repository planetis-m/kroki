#!/usr/bin/env python3
# Diagnostic only: quantify the noinline workaround with a Result API.
import hashlib
import json
from pathlib import Path
import re
import subprocess
import run as common

root=Path(__file__).resolve().parent
common.RESULTS.mkdir(exist_ok=True)
common.os.sched_setaffinity(0,{common.CPU})
name='result-noinline-control'
args=['nimony','c','--ff','-d:release','--path:'+str(root/'controls'),
      '--nimcache:'+str(root/'build'/name),'--out:'+str(root/'build'/(name+'.exe')),
      '--cc:'+str(root/'profile-gcc'),str(root/'workload.nim')]
r=common.run(args)
(root/'results/build-control.log').write_text(r.stdout+r.stderr)
rows=[]
for scenario,frequency in [('scalar',0),('scalar',100),('deep',0),('record-late',0),('record-late',10),('array',0),('write-early',0),('write-late',100),('jsonlines',100)]:
 filename=root/'results'/f'control-{scenario}-{frequency}.out'
 r=common.run(['valgrind','--tool=cachegrind','--cache-sim=no','--branch-sim=yes','--cachegrind-out-file='+str(filename),str(root/'build'/(name+'.exe')),scenario,str(frequency),str(common.COUNTER_N)])
 raw=filename.read_text()
 events=re.search(r'^events: (.*)$',raw,re.M)[1].split()
 vals=list(map(int,re.search(r'^summary: (.*)$',raw,re.M)[1].split()))
 expected=next(x['output'] for x in json.loads((root/'results/validation.json').read_text()) if x['scenario']==scenario and x['frequency']==frequency)
 assert r.stdout.strip()==expected,(scenario,frequency,r.stdout,expected)
 rows.append(dict(scenario=scenario,frequency=frequency,mode=name,n=common.COUNTER_N,**dict(zip(events,vals))))
print('noinline control validated',len(rows),'workloads',flush=True)
(root/'results/control.json').write_text(json.dumps(dict(command=args,source_sha256=hashlib.sha256((root/'controls/kroki.nim').read_bytes()).hexdigest(),rows=rows),indent=2)+'\n')
