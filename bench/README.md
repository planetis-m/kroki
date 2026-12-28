# kroki performance probes

Each program isolates one parsing or writing path and prints only a checksum,
never elapsed time. Profile with `bench/cachegrind.sh`, which compares release
instruction counts against `baseline.txt`.

- `read_strings_plain` — unescaped string fast path and destination allocation.
- `read_strings_escaped` — escape decoding and Unicode escape handling.
- `read_objects_known` — compile-time `fieldPairs` mapping for known object fields.
- `read_custom_enums` — custom string matcher dispatch to a tolerant enum.
- `read_custom_fields` — borrowed-span custom field dispatch and unknown-field skipping.
- `read_open_fields` — arbitrary keys materialized into their final destination.
- `read_unknown_skip` — nested unknown object and array skipping.
- `read_integers` — checked integer accumulation.
- `read_arrays` — fixed-size array element traversal.
- `read_tuples` — positional tuple field traversal.
- `read_sets` — hashed set construction from an array.
- `read_tables` — string-keyed table construction from an object.
- `read_floats_fast` — short decimals that `parseFloat` converts on its fast path.
- `read_floats_fallback` — long mantissas past the fast path.
- `read_raw_values` — `RawJson` capture through value skipping.
- `read_canonical_fields` — canonical re-emission of ordinary and escaped object fields.
- `write_strings` — direct escaping of plain and escaped strings.
- `write_small` — repeated serialization of tiny scalar values.
- `write_integers` — integer serialization into the writer buffer.
- `write_floats` — shortest round-trip float formatting.
- `write_objects` — object field names, values, and writer composition.
- `write_raw` — trusted `RawJson` serialization.
- `write_sets` — ordered hashed-set serialization.
- `write_tables` — ordered string-keyed table serialization.
