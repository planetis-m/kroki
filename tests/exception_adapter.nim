# Test-only migration adapter. Never imported by src or measured benchmarks.
import std/[result, assertions]
import kroki

proc checkedFromJson*[T](input: string; typ: typedesc[T];
    unknownFields = ufSkip): Result[T, JsonError] {.untyped.} =
  try:
    result = ok[T, JsonError](fromJson(input, T, unknownFields))
  except JsonException as e:
    result = err[T, JsonError](JsonError(kind: e.code, pos: e.pos))
  except:
    raiseAssert("unexpected exception type")

proc checkedToJson*[T](value: T): Result[string, JsonError] {.untyped.} =
  try:
    result = ok[string, JsonError](toJson(value))
  except JsonException as e:
    result = err[string, JsonError](JsonError(kind: e.code, pos: e.pos))
  except:
    raiseAssert("unexpected exception type")

iterator checkedJsonLines*[T](input: string;
    unknownFields = ufSkip): Result[T, JsonError] {.untyped, sideEffect.} =
  # Buffer test observations, then yield in original line order. Production
  # jsonLines uses the callback directly and creates no Result objects.
  var observations: seq[Result[T, JsonError]] = @[]
  let handler = proc(e: JsonException) {.closure.} =
    observations.add err[T, JsonError](JsonError(kind: e.code, pos: e.pos))
  for value in jsonLines[T](input, handler, unknownFields):
    observations.add ok[T, JsonError](value)
  for observation in observations: yield observation
