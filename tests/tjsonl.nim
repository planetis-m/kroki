# `jsonLines` checks: bad lines, empty lines, CRLF line endings, and error
# positions counted from the start of the whole input.
import std/[assertions, result]
import kroki
import helpers

proc jsonLinesBasics() =
  var collected: seq[int] = @[]
  var failures: seq[int] = @[]
  for line in jsonLines[int]("1\n\n2 \r\nx\n3"):
    case line
    of Ok(value): collected.add value
    of Err(e): failures.add e.pos
  # A bad line does not stop the rest; its position counts from the input start.
  check collected == @[1, 2, 3]
  check failures == @[7]

proc jsonLinesEmptyAndCrlf() =
  var values: seq[int] = @[]
  var errors = 0
  for line in jsonLines[int]("1\r\n2\r\n"):
    case line
    of Ok(value): values.add value
    of Err(_): inc errors
  check values == @[1, 2] and errors == 0

  var blank: seq[int] = @[]
  for line in jsonLines[int]("\r\n1\r\n\r\n\n2\r\n\r"):
    case line
    of Ok(value): blank.add value
    of Err(_): check false
  check blank == @[1, 2]

  var empty = 0
  for _ in jsonLines[int](""):
    inc empty
  check empty == 0

  var trailing: seq[int] = @[]
  for line in jsonLines[int]("5\n"):
    case line
    of Ok(value): trailing.add value
    of Err(_): check false
  check trailing == @[5]

proc main() =
  jsonLinesBasics()
  jsonLinesEmptyAndCrlf()

main()
