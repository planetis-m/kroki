#!/bin/sh
# usage: runtests.sh <define>
cd "$(dirname "$0")/.."
export PATH=$HOME/Projects/nimony/bin:$PATH TMPDIR=$PWD/tmp
d=$1
for t in tdecode tencode terrors tcustom tjsonl tfloats treadme toom; do
  extra=""; [ $t = toom ] && extra="-d:nimMaxHeap=4 -d:nimHardenOutOfMem"
  for cfg in "debug:" "release:-d:release" "danger:-d:danger" "asan:-d:release --cc:tests/asan-gcc"; do
    name=${cfg%%:*}; flags=${cfg#*:}
    if ASAN_OPTIONS=detect_leaks=0 nimony c -r $flags $extra -d:$d --nimcache:tmp/tc-$d-$name tests/$t.nim > tmp/log-$d-$t-$name.txt 2>&1; then
      echo "$d $t $name PASS"
    else
      echo "$d $t $name FAIL: $(grep -v '^ ' tmp/log-$d-$t-$name.txt | tail -2 | tr '\n' ' ')"
    fi
  done
done
rm -rf tmp/tc-$d-*
