import std/[os, syncio]

# Run from the repository root: `nimony c -r tests/tester.nim`.

const
  Tests = [
    ("tdecode", ""), ("tencode", ""), ("terrors", ""), ("tcustom", ""),
    ("tjsonl", ""), ("tfloats", ""), ("treadme", ""), ("tintegers", ""),
    ("toom", "-d:nimMaxHeap=4 -d:nimHardenOutOfMem")
  ]
  # Nimony strings are always SSO, so there is no string-layout variant to
  # cover. ASan sees the stack, globals and libc calls; heap blocks come from
  # Nimony's own allocator, which ASan does not instrument.
  # `--cc` rejects flags, so they live in a compiler wrapper.
  Asan = "--cc:tests/asan-gcc"
  Configs = [
    ("debug", ""),
    ("release", "-d:release"),
    ("danger", "-d:danger"),
    ("asan", "-d:release " & Asan)
  ]

proc main() =
  if execShellCmd("mkdir -p tests/nimcache") != 0:
    quit "FAILURE: could not create tests/nimcache"
  for (test, testFlags) in Tests:
    echo "Testing ", test
    # The configurations have separate caches, so they run side by side. Each
    # prints its log only when it fails.
    var script = ""
    var waits = "status=0"
    for (name, flags) in Configs:
      let cache = "tests/nimcache/" & name
      let command = "ASAN_OPTIONS=detect_leaks=0 nimony c -r " & flags & " " & testFlags &
        " --outdir:" & cache & " --nimcache:" & cache & " tests/" & test & ".nim"
      script.add "{ " & command & " > " & cache & ".log 2>&1 || { cat " & cache &
        ".log; echo 'FAILURE " & command & "'; false; }; } & " & name & "=$!\n"
      waits.add "; wait $" & name & " || status=1"
    if execShellCmd(script & waits & "; exit $status") != 0:
      quit "FAILURE " & test
  if execShellCmd("rm -rf tests/nimcache") != 0:
    quit "FAILURE: could not remove tests/nimcache"
  echo "All test configurations completed."

main()
