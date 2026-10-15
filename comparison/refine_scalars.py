#!/usr/bin/env python3
"""Longer scalar batches to check the shortest initial timings for startup bias."""
import json
import os
from pathlib import Path
import shlex
import run as common

os.sched_setaffinity(0,{common.CPU})
for frequency,n in [(0,20_000_000),(100,10_000_000)]:
 commands=[shlex.join(map(str,common.command(mode,'scalar',frequency,n))) for mode in common.MODES]
 for reverse in [False,True]:
  name=f'timing-'+('reverse-' if reverse else '')+f'scalar-{frequency}.json'
  p=common.RESULTS/name
  if p.exists():p.rename(p.with_name('initial-'+p.name))
  common.run(['hyperfine','--warmup','3','--runs','10','--export-json',p,*(reversed(commands) if reverse else commands)])
  d=json.loads(p.read_text());d['iterations']=n;d['note']='Longer batches replace initial scalar 0% and 100% timings; both orders always repeated.'
  p.write_text(json.dumps(d,indent=2)+'\n')
 print('refined scalar',frequency,flush=True)
