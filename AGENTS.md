# kroki

Typed JSON for Nimony: decode straight into Nim types, encode straight into a
string. One file, `src/kroki.nim`. No dependencies beyond the Nimony stdlib.

## Public API (keep it this small)

`fromJson(input, T)` and `toJson(value)` return `Result[_, JsonError]`;
`jsonLines[T](input)` yields one `Result` per line. Customization is ordinary
`readJson`/`writeJson` overloads, using `JsonParser` (`kind`, `jsonFields`,
`skipJson`, `hasError`, `parseError(kind)`) and `JsonWriter` (`write`,
`escapeJson`, `writeError(kind)`). Plus `RawJson`, `CanonRawJson`,
`JsonError`/`JsonErrorKind`, and `UnknownFieldPolicy`. No hooks, visitors,
registries, DOM, or token objects.

## Errors

- Nothing raises. Parser and writer keep the first error (`kind`, `pos`) and
  turn later work into no-ops; entry points wrap it in a `Result` once.
- Errors carry no text. Add a `JsonErrorKind` plus an entry in the keyed
  `ErrorMessages` table; object/array kinds stay adjacent pairs.
- Reject malformed structure, bad escapes, integer overflow and trailing data.
  Keep number grammar as permissive as `parseFloat`. Preserve unpaired
  surrogate escapes. `RawJson` keeps the original bytes.

## Code

- Generics are checked: constrain with `JsonReadable`/`JsonWritable` and
  stdlib concepts. Don't use `{.untyped.}` or `std/typetraits` (it runs plugins
  at compile time).
- The parser holds `data: openArray[char]` and an `int` cursor. Inside the
  parser, positions are `int`s using half-open `[start, stop)` ranges; make an
  `openArray` view only where bytes leave the parser (a `yield`).
- Don't write `move` on a last use; Nimony moves it already.
- `{.assume.}` only where a check exists just for the prover and the code
  already guarantees the fact, never for anything that depends on input.
- Helpers stay short; merge duplicate paths with the same invariants; don't
  wrap a single call.

## Performance

- Decide with Cachegrind instruction counts (`bench/cachegrind.sh`), one
  change at a time, release builds only. Update `bench/baseline.txt` with each
  accepted change.
- `{.inline.}` makes Nimony emit a copy into every C file that uses the proc,
  so gcc can inline across modules. `{.alwaysInline.}` does not inline across
  modules and becomes an extern call: measure before using it.
- When a hot proc gets slower, compare the generated C (inlining decisions,
  `memcmp` calls) before changing the algorithm.

## Verification

    nimony c -r tests/tester.nim     # debug, release, danger, ASan

Add a focused regression test for every parser fast-path or fallback change
and every new error kind.
