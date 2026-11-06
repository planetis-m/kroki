# kroki

Typed JSON for Nimony. `src/kroki.nim` plus its number code in `src/kroki/`,
no dependencies beyond the Nimony stdlib. Decodes straight into Nim types and
encodes straight into a string: no DOM, no token objects.

`src/kroki/` holds number conversion copied from the Nimony stdlib and kept
here: `intparse` (integers, read by `readInt`), `dec2flt` (floats, read by
`readFloat`), `formatint` and `formatfloat` (the writer). `parseDecimal` and
`dec2flt` read exactly JSON's number grammar. `addInt` and `addFloat`
clash with `system`'s, so `kroki.nim` calls them qualified, from a proc: in a
template with an untyped parameter Nimony drops the qualifier of an
overloaded call (a Nimony bug).

## API

Keep the public surface this small:

- `fromJson(input, T)`, `toJson(value)` and `jsonLines[T](input)` return
  `Result[_, JsonError]`.
- Customization is ordinary `readJson`/`writeJson` overloads, with
  `JsonParser` (`kind`, `jsonFields`, `skipJson`, `hasError`, `parseError`)
  and `JsonWriter` (`write`, `escapeJson` on a string or borrowed
  `openArray[char]`, `writeError`).
- Also public: `RawJson`, `CanonRawJson`, `JsonError`, `JsonErrorKind`,
  `JsonKind`, `UnknownFieldPolicy`, and `==`/`$` on borrowed
  `openArray[char]` field names.

Don't add hooks, visitors, registries or runtime polymorphism. Anything new
public needs a reason that a custom reader or writer can't work around.

## Errors

- Nothing raises. Parser and writer keep the first error (`kind`, `pos`), and
  later work becomes a no-op. Entry points wrap that error in a `Result` once.
- Errors carry no text. A new failure gets a `JsonErrorKind` and an entry in
  `ErrorMessages`. Object/array kinds stay adjacent pairs, because
  `containerError` uses `succ`.
- Reject malformed structure, bad escapes, integer overflow and trailing data.
  Numbers follow RFC 8259 in the parsers themselves: `-` only, a leading `0`
  is the whole integer part, a `.` needs digits on both sides, no `_`, `nan`
  or `inf`. Integer overflow is reported at the start of the number, and any
  `-` number, `-0` included, overflows an unsigned type. Unpaired surrogate
  escapes are kept as-is. `RawJson` keeps the original bytes.

## Code

- Generics are checked: constrain with `JsonReadable`/`JsonWritable` or
  stdlib concepts. No `{.untyped.}` and no `std/typetraits` in `src`.
- Inside the parser, positions are `int` half-open `[start, stop)` ranges.
  Make an `openArray` view only where bytes leave the parser.
- Optional values are `std/opt` `Opt[T]` (null or absent reads as none, none
  writes null). A module that decodes a type with an `Opt` field must import
  `std/opt` itself, or `default(T)` is ambiguous (a Nimony bug).
- Don't write `move` on a last use, because Nimony already moves it.
- Use `{.assume.}` only for a fact the code already guarantees and the prover
  can't see, never for anything that depends on input.
- Keep helpers short, merge paths that share invariants, and don't wrap a
  single call.

## Tests

    nimony c -r tests/tester.nim    # debug, release, danger, ASan

- Topic files share fixtures and the `check`/`decoded`/`rejects`/`encoded`/
  `errorOf` helpers in `tests/helpers.nim`. `treadme.nim` mirrors the README
  code blocks, so change both together.
- Add a focused test for every parser fast path or fallback change, and an
  `expectError` line in `terrors.nim` for every new error kind.
  `jeOutOfMemory` needs a capped heap instead, so `toom.nim` runs with the
  per-test flags in `tester.nim`.
- `case` on a `Result` doesn't compile inside `{.untyped.}` generics yet, so
  test helpers use `isErr`/`get`/`error`. Avoid `unsafeGet`, which raises.

## Performance

- Decide with Cachegrind instruction counts from `bench/cachegrind.sh`
  (release builds), one change at a time. Keep a change only if the relevant
  benches improve, and then run `bench/cachegrind.sh --update`.
- `{.inline.}` copies a proc into every C file that uses it, so gcc can inline
  it across modules. `{.alwaysInline.}` cannot inline across modules, so
  measure before using it.
- When a hot proc slows down, read the generated C (inlining, `memcmp` calls)
  before changing the algorithm.
