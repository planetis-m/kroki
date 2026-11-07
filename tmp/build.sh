#!/bin/sh
# build.sh <outroot> <variant list...>
cd "$(dirname "$0")"
export PATH=$HOME/Projects/nimony/bin:$PATH TMPDIR=$PWD
out=$1; shift
for v in "$@"; do
  case $v in A) d=none; s=src-A;; B) d=krokiIntStd; s=src-A;; C) d=krokiIntC; s=src-A;; C1) d=krokiIntC; s=src-C1;; C4) d=krokiIntC; s=src-C4;; esac
  mkdir -p $out/$v
  for f in b20/$s/read_*.nim; do
    b=$(basename $f .nim)
    (cd b20/$s && nimony c -d:release -d:$d --outdir:../../$out/$v --nimcache:../../nc-$v-$b $b.nim >/dev/null 2>&1) || echo "FAIL $v $b"
    rm -rf nc-$v-$b
  done
done
