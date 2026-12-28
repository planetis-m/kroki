#!/bin/sh
# Builds and measures the focused benchmarks under Cachegrind, comparing the
# release instruction counts against bench/baseline.txt.
#
# Usage:
#   bench/cachegrind.sh              # compare every bench against the baseline
#   bench/cachegrind.sh read_arrays  # compare one or more named benches
#   bench/cachegrind.sh --update     # rewrite baseline.txt with the counts
#
# Run from the repository root. The temporary build and nimcache directory is
# always removed, because build caches can fill the disk.

cd "$(dirname "$0")"

all_benches="read_strings_plain read_strings_escaped read_objects_known \
read_custom_enums read_custom_fields read_open_fields read_unknown_skip \
read_integers read_arrays read_tuples read_sets read_tables \
read_floats_fast read_floats_fallback read_raw_values read_canonical_fields \
write_strings write_small write_integers write_floats write_objects write_raw \
write_sets write_tables"

update=0
benches=""
for arg in "$@"; do
  if [ "$arg" = "--update" ]; then
    update=1
  else
    benches="$benches $arg"
  fi
done
if [ -z "$benches" ]; then
  benches=$all_benches
fi

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
results="$tmp/results"

# Instruction counts do not depend on the machine load, so the benches run side
# by side, each with its own cache. A build uses several cores by itself.
jobs=$(( ($(nproc 2>/dev/null || echo 2) + 1) / 2 ))
printf '%s\n' $benches | xargs -P "$jobs" -I {} sh -c '
  name=$1; dir=$2/$1; mkdir "$dir"
  nimony c -d:release --outdir:"$dir" --nimcache:"$dir" "$name.nim" >/dev/null \
    || { echo "build failed: $name" >&2; exit 1; }
  valgrind --tool=cachegrind --cache-sim=no --cachegrind-out-file=/dev/null \
      "$dir/$name" >"$dir/log" 2>&1 \
    || { echo "bench failed: $name" >&2; exit 1; }
  now=$(sed -n "s/.*I refs:[[:space:]]*\([0-9,][0-9,]*\).*/\1/p" "$dir/log" | tr -d ,)
  if [ -z "$now" ]; then
    echo "no instruction count for $name" >&2
    exit 1
  fi
  echo "$name $now" >> "$2/results"
' sh {} "$tmp" || exit 1

if [ "$update" -eq 1 ]; then
  if [ -f baseline.txt ]; then
    awk 'NR==FNR { m[$1]=$2; next } { m[$1]=$2 } END { for (k in m) print k, m[k] }' \
      baseline.txt "$results" | sort > "$tmp/merged"
  else
    sort "$results" > "$tmp/merged"
  fi
  mv "$tmp/merged" baseline.txt
  echo "Updated baseline.txt"
else
  printf '%-24s %16s %16s %10s\n' "name" "baseline" "now" "change"
  for name in $benches; do
    now=$(awk -v n="$name" '$1 == n {print $2}' "$results")
    base=$(awk -v n="$name" '$1 == n {print $2}' baseline.txt 2>/dev/null)
    if [ -z "$base" ]; then
      printf '%-24s %16s %16s %10s\n' "$name" "-" "$now" "-"
    else
      awk -v n="$name" -v b="$base" -v w="$now" 'BEGIN {
        pct = (w - b) / b * 100;
        printf "%-24s %16s %16s %+9.2f%%\n", n, b, w, pct
      }'
    fi
  done
fi
