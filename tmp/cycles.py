import subprocess, sys, statistics, json
order = sys.argv[1]           # fwd or rev
rounds = int(sys.argv[2])
core = sys.argv[3]
import os
variants = os.environ.get("VARIANTS", "A,B,C,C1").split(",")
if order == "rev": variants = variants[::-1]
benches = sys.argv[4].split(",")
res = {b: {v: [] for v in variants} for b in benches}
for r in range(rounds):
    for b in benches:
        for v in variants:
            out = subprocess.run(["perf", "stat", "-e", "cpu_core/cycles/u", "-x,", "taskset", "-c", core, f"bin/{v}/{b}"],
                                 capture_output=True, text=True).stderr
            for line in out.splitlines():
                if "cpu_core/cycles" in line:
                    f = line.split(",")
                    if f[0].isdigit(): res[b][v].append(int(f[0]))
json.dump(res, open(f"cycles-{order}-{sys.argv[5]}.json", "w"))
for b in benches:
    base = statistics.median(res[b]["A"])
    print(b, " ".join(f"{v}={statistics.median(res[b][v])/1e6:.3f}M({statistics.median(res[b][v])/base*100-100:+.1f}%,n={len(res[b][v])})" for v in variants))
