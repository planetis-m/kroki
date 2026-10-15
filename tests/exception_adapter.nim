# Test-only migration adapter. Never imported by src or measured benchmarks.
import std/result
import kroki

proc checkedFromJson*[T](input: string; typ: typedesc[T];
    unknownFields = ufSkip): Result[T, JsonError] {.untyped.} =
  try:
    result = ok[T, JsonError](fromJson(input, T, unknownFields))
  except JsonErrorCode as e:
    result = err[T, JsonError](lastJsonError)

proc checkedToJson*[T](value: T): Result[string, JsonError] {.untyped.} =
  try:
    result = ok[string, JsonError](toJson(value))
  except JsonErrorCode as e:
    result = err[string, JsonError](lastJsonError)

iterator checkedJsonLines*[T](input: string;
    unknownFields = ufSkip): Result[T, JsonError] {.untyped, sideEffect.} =
  # Buffer test observations, then yield in original line order. Production
  # jsonLines uses the callback directly and creates no Result objects.
  var observations: seq[Result[T, JsonError]] = @[]
  let handler = proc(e: JsonErrorCode) {.closure.} =
    observations.add err[T, JsonError](lastJsonError)
  for value in jsonLines[T](input, handler, unknownFields):
    observations.add ok[T, JsonError](value)
  for observation in observations: yield observation
