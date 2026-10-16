# Passing smoke test for a typed handler around a protected raising leaf.
import std/[result, syncio]

type MyException = ref object of Exception
proc leaf[T](): T {.untyped, raises: MyException, noinline.} =
  raise MyException(msg: "bad")
proc handled[T](): Result[T, string] {.untyped.} =
  result = err[T, string]("not completed")
  try:
    result = ok[T, string](leaf[T]())
  except MyException as e:
    result = err[T, string](e.msg)

echo handled[int]().isErr
