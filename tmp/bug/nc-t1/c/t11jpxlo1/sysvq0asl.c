#define NIM_INTBITS 64
/* GENERATED CODE. DO NOT EDIT. */

#ifdef __cplusplus
#  if __cplusplus >= 201103L
#    /* nullptr is more type safe (less implicit conversions than 0) */
#    define NIM_NIL nullptr
#  else
#    // both `((void*)0)` and `NULL` would cause codegen to emit
#    // error: assigning to 'Foo *' from incompatible type 'void *'
#    // but codegen could be fixed if need. See also potential caveat regarding
#    // NULL.
#    // However, `0` causes other issues, see #13798
#    define NIM_NIL 0
#  endif
#else
#  include <stdbool.h>
#  define NIM_NIL NULL
#endif

#ifdef __cplusplus
#define NB8 bool
#elif (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901)
// see #13798: to avoid conflicts for code emitting `#include <stdbool.h>`
#define NB8 _Bool
#else
typedef unsigned char NB8; // best effort
#endif

/* Assembler-name prefix for `__asm__` symbol labels: Mach-O prepends an
   underscore to C identifiers, ELF/PE(x64) do not. Used via string-literal
   concatenation: __asm__(NIM_ASM_PREFIX "write"). */
#ifdef __APPLE__
#define NIM_ASM_PREFIX "_"
#else
#define NIM_ASM_PREFIX ""
#endif

/* The spin-wait hint behind `std/atomics`'s `cpuRelax` (the `CpuRelax`
   intrinsic row). A macro rather than a builtin named on the Nimony side,
   because WHICH instruction it is depends on the target the C compiler is
   configured for, which Nimony does not know: `__builtin_ia32_pause` does not
   exist off x86 and there is no ARM builtin portable across GCC and clang to
   name instead. Every arm is a hint and nothing more, so a target with no
   spelling for it gets an empty statement — the loop still spins correctly,
   it just does not tell the core it is waiting. */
#if defined(__GNUC__) || defined(__clang__)
#  if defined(__i386__) || defined(__x86_64__)
#    define NIM_CPU_RELAX() __builtin_ia32_pause()
#  elif defined(__aarch64__) || defined(__arm__)
#    define NIM_CPU_RELAX() __asm__ __volatile__("yield" ::: "memory")
#  else
#    define NIM_CPU_RELAX() ((void)0)
#  endif
#elif defined(_MSC_VER) && (defined(_M_IX86) || defined(_M_X64))
#  include <intrin.h>
#  define NIM_CPU_RELAX() _mm_pause()
#else
#  define NIM_CPU_RELAX() ((void)0)
#endif

typedef unsigned char NC8;

typedef float NF32;
typedef double NF64;
#if defined(__BORLANDC__) || defined(_MSC_VER)
typedef signed char NI8;
typedef signed short int NI16;
typedef signed int NI32;
typedef __int64 NI64;
/* XXX: Float128? */
typedef unsigned char NU8;
typedef unsigned short int NU16;
typedef unsigned int NU32;
typedef unsigned __int64 NU64;
#elif defined(HAVE_STDINT_H)
#ifndef USE_NIM_NAMESPACE
#  include <stdint.h>
#endif
typedef int8_t NI8;
typedef int16_t NI16;
typedef int32_t NI32;
typedef int64_t NI64;
typedef uint8_t NU8;
typedef uint16_t NU16;
typedef uint32_t NU32;
typedef uint64_t NU64;
#elif defined(HAVE_CSTDINT)
#ifndef USE_NIM_NAMESPACE
#  include <cstdint>
#endif
typedef std::int8_t NI8;
typedef std::int16_t NI16;
typedef std::int32_t NI32;
typedef std::int64_t NI64;
typedef std::uint8_t NU8;
typedef std::uint16_t NU16;
typedef std::uint32_t NU32;
typedef std::uint64_t NU64;
#else
/* Unknown compiler/version, do our best */
#ifdef __INT8_TYPE__
typedef __INT8_TYPE__ NI8;
#else
typedef signed char NI8;
#endif
#ifdef __INT16_TYPE__
typedef __INT16_TYPE__ NI16;
#else
typedef signed short int NI16;
#endif
#ifdef __INT32_TYPE__
typedef __INT32_TYPE__ NI32;
#else
typedef signed int NI32;
#endif
#ifdef __INT64_TYPE__
typedef __INT64_TYPE__ NI64;
#else
typedef long long int NI64;
#endif
/* XXX: Float128? */
#ifdef __UINT8_TYPE__
typedef __UINT8_TYPE__ NU8;
#else
typedef unsigned char NU8;
#endif
#ifdef __UINT16_TYPE__
typedef __UINT16_TYPE__ NU16;
#else
typedef unsigned short int NU16;
#endif
#ifdef __UINT32_TYPE__
typedef __UINT32_TYPE__ NU32;
#else
typedef unsigned int NU32;
#endif
#ifdef __UINT64_TYPE__
typedef __UINT64_TYPE__ NU64;
#else
typedef unsigned long long int NU64;
#endif
#endif

#ifdef NIM_INTBITS
#  if NIM_INTBITS == 64
typedef NI64 NI;
typedef NU64 NU;
#  elif NIM_INTBITS == 32
typedef NI32 NI;
typedef NU32 NU;
#  elif NIM_INTBITS == 16
typedef NI16 NI;
typedef NU16 NU;
#  elif NIM_INTBITS == 8
typedef NI8 NI;
typedef NU8 NU;
#  else
#    error "invalid bit width for int"
#  endif
#endif

#define NIM_TRUE true
#define NIM_FALSE false

#define _GNU_SOURCE

// Include math.h to use `NAN` that should be defined in C compilers supports C99.
#include <math.h>

// Define NAN in case math.h doesn't define it.
// NAN definition copied from math.h included in the Windows SDK version 10.0.14393.0
#ifndef NAN
#  ifndef _HUGE_ENUF
#    define _HUGE_ENUF  1e+300  // _HUGE_ENUF*_HUGE_ENUF must overflow
#  endif
#  define NAN_INFINITY ((float)(_HUGE_ENUF * _HUGE_ENUF))
#  define NAN ((float)(NAN_INFINITY * 0.0F))
#endif

#ifndef INF
#  ifdef INFINITY
#    define INF INFINITY
#  elif defined(HUGE_VAL)
#    define INF  HUGE_VAL
#  elif defined(_MSC_VER)
#    include <float.h>
#    define INF (DBL_MAX+DBL_MAX)
#  else
#    define INF (1.0 / 0.0)
#  endif
#endif

#if defined(__GNUC__) || defined(_MSC_VER)
#  define IL64(x) x##LL
#else /* works only without LL */
#  define IL64(x) ((NI64)x)
#endif


/* ------------ ignore typical warnings in Nim-generated files ------------- */
#if defined(__GNUC__) || defined(__clang__)
#  pragma GCC diagnostic ignored "-Wswitch-bool"
#  pragma GCC diagnostic ignored "-Wformat"
#  pragma GCC diagnostic ignored "-Wpointer-sign"
#  if defined(__clang__)
#    pragma GCC diagnostic ignored "-Wincompatible-pointer-types-discards-qualifiers"
#  else
#    pragma GCC diagnostic ignored "-Wdiscarded-qualifiers"
#  endif
#endif



/* ------------------------------------------------------------------- */
#ifdef  __cplusplus
#  define NIM_EXTERNC extern "C"
#else
#  define NIM_EXTERNC
#endif

#if defined(WIN32) || defined(_WIN32) /* only Windows has this mess... */
#  define N_LIB_PRIVATE
#  define N_CDECL(rettype, name) rettype __cdecl name
#  define N_STDCALL(rettype, name) rettype __stdcall name
#  define N_SYSCALL(rettype, name) rettype __syscall name
#  define N_FASTCALL(rettype, name) rettype __fastcall name
#  define N_THISCALL(rettype, name) rettype __thiscall name
#  define N_SAFECALL(rettype, name) rettype __stdcall name
/* function pointers with calling convention: */
#  define N_CDECL_PTR(rettype, name) rettype (__cdecl *name)
#  define N_STDCALL_PTR(rettype, name) rettype (__stdcall *name)
#  define N_SYSCALL_PTR(rettype, name) rettype (__syscall *name)
#  define N_FASTCALL_PTR(rettype, name) rettype (__fastcall *name)
#  define N_THISCALL_PTR(rettype, name) rettype (__thiscall *name)
#  define N_SAFECALL_PTR(rettype, name) rettype (__stdcall *name)

#  ifdef __EMSCRIPTEN__
#    define N_LIB_EXPORT  NIM_EXTERNC __declspec(dllexport) __attribute__((used))
#    define N_LIB_EXPORT_VAR  __declspec(dllexport) __attribute__((used))
#  else
#    define N_LIB_EXPORT  NIM_EXTERNC __declspec(dllexport)
#    define N_LIB_EXPORT_VAR  __declspec(dllexport)
#  endif
#  define N_LIB_IMPORT  extern __declspec(dllimport)
#else
#  define N_LIB_PRIVATE __attribute__((visibility("hidden")))
#  if defined(__GNUC__)
#    define N_CDECL(rettype, name) rettype name
#    define N_STDCALL(rettype, name) rettype name
#    define N_SYSCALL(rettype, name) rettype name
#    define N_FASTCALL(rettype, name) __attribute__((fastcall)) rettype name
#    define N_SAFECALL(rettype, name) rettype name
/*   function pointers with calling convention: */
#    define N_CDECL_PTR(rettype, name) rettype (*name)
#    define N_STDCALL_PTR(rettype, name) rettype (*name)
#    define N_SYSCALL_PTR(rettype, name) rettype (*name)
#    define N_FASTCALL_PTR(rettype, name) __attribute__((fastcall)) rettype (*name)
#    define N_SAFECALL_PTR(rettype, name) rettype (*name)
#  else
#    define N_CDECL(rettype, name) rettype name
#    define N_STDCALL(rettype, name) rettype name
#    define N_SYSCALL(rettype, name) rettype name
#    define N_FASTCALL(rettype, name) rettype name
#    define N_SAFECALL(rettype, name) rettype name
/*   function pointers with calling convention: */
#    define N_CDECL_PTR(rettype, name) rettype (*name)
#    define N_STDCALL_PTR(rettype, name) rettype (*name)
#    define N_SYSCALL_PTR(rettype, name) rettype (*name)
#    define N_FASTCALL_PTR(rettype, name) rettype (*name)
#    define N_SAFECALL_PTR(rettype, name) rettype (*name)
#  endif
#  ifdef __EMSCRIPTEN__
#    define N_LIB_EXPORT NIM_EXTERNC __attribute__((visibility("default"), used))
#    define N_LIB_EXPORT_VAR  __attribute__((visibility("default"), used))
#  else
#    define N_LIB_EXPORT NIM_EXTERNC __attribute__((visibility("default")))
#    define N_LIB_EXPORT_VAR  __attribute__((visibility("default")))
#  endif
#  define N_LIB_IMPORT  extern
#endif

#if defined(__BORLANDC__) || defined(_MSC_VER) || defined(WIN32) || defined(_WIN32)
/* these compilers have a fastcall so use it: */
#  define N_NIMCALL(rettype, name) rettype __fastcall name
#  define N_NIMCALL_PTR(rettype, name) rettype (__fastcall *name)
#else
#  define N_NIMCALL(rettype, name) rettype name /* no modifier */
#  define N_NIMCALL_PTR(rettype, name) rettype (*name)
#endif

#define N_NOCONV(rettype, name) rettype name
/* specify no calling convention */
#define N_NOCONV_PTR(rettype, name) rettype (*name)

/* calling convention mess ----------------------------------------------- */
#if defined(__GNUC__) || defined(__TINYC__)
  /* these should support C99's inline */
#  define N_INLINE(rettype, name) inline rettype name
#elif defined(__BORLANDC__) || defined(_MSC_VER)
/* Borland's compiler is really STRANGE here; note that the __fastcall
   keyword cannot be before the return type, but __inline cannot be after
   the return type, so we do not handle this mess in the code generator
   but rather here. */
#  define N_INLINE(rettype, name) __inline rettype name
#else /* others are less picky: */
#  define N_INLINE(rettype, name) rettype __inline name
#endif

#define N_INLINE_PTR(rettype, name) rettype (*name)

#if defined(__GNUC__) || defined(__ICC__)
#  define N_NOINLINE __attribute__((__noinline__))
#elif defined(_MSC_VER)
#  define N_NOINLINE __declspec(noinline)
#else
#  define N_NOINLINE
#endif

#define N_NOINLINE_PTR(rettype, name) rettype (*name)

#if defined(_MSC_VER)
#  define NIM_ALIGN(x)  __declspec(align(x))
#  define NIM_ALIGNOF(x) __alignof(x)
#else
#  define NIM_ALIGN(x)  __attribute__((aligned(x)))
#  define NIM_ALIGNOF(x) __alignof__(x)
#endif

#include <stddef.h>


/*
  NIM_THREADVAR declaration based on
  https://stackoverflow.com/questions/18298280/how-to-declare-a-variable-as-thread-local-portably
*/
#if defined _WIN32
#  if defined _MSC_VER || defined __BORLANDC__
#    define NIM_THREADVAR __declspec(thread)
#  else
#    define NIM_THREADVAR __thread
#  endif
#elif defined _WIN32 && ( \
       defined _MSC_VER || \
       defined __ICL || \
       defined __BORLANDC__ )
#  define NIM_THREADVAR __declspec(thread)
#elif defined(__TINYC__) || defined(__GENODE__)
#  define NIM_THREADVAR
/* note that ICC (linux) and Clang are covered by __GNUC__ */
#elif defined __GNUC__ || \
       defined __SUNPRO_C || \
       defined __xlC__
#  define NIM_THREADVAR __thread
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112 && !defined __STDC_NO_THREADS__
#  define NIM_THREADVAR _Thread_local
#else
#  error "Cannot define NIM_THREADVAR"
#endif

/* define NIM_STATIC_ASSERT */
#if defined(__cplusplus)
#define NIM_STATIC_ASSERT(x, msg) static_assert((x), msg)
#else
#define NIM_STATIC_ASSERT(x, msg) _Static_assert((x), msg)
#endif

// Test to see if Nim and the C compiler agree on the size of a pointer.
NIM_STATIC_ASSERT(sizeof(NI) == sizeof(void*) && NIM_INTBITS == sizeof(NI)*8, "Pointer size mismatch between Nim and C/C++ backend. You probably need to setup the backend compiler for target CPU.");

N_INLINE(NB8, _Qlengc_div_sll_overflow)(long long int a, long long int b, long long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE;
  }
  if (a == (long long int)(((unsigned long long int)1) << (sizeof(long long int) * 8 - 1)) && b == -1) {
    *res = a;
    return NIM_TRUE;
  }
  *res = a / b;
  return NIM_FALSE;
}

N_INLINE(NB8, _Qlengc_div_sl_overflow)(long int a, long int b, long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE;
  }
  if (a == (long int)(((unsigned long int)1) << (sizeof(long int) * 8 - 1)) && b == -1) {
    *res = a;
    return NIM_TRUE;
  }
  *res = a / b;
  return NIM_FALSE;
}

N_INLINE(NB8, _Qlengc_div_ull_overflow)(unsigned long long int a, unsigned long long int b, unsigned long long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE; /* Overflow: division by zero */
  }
  *res = a / b;
  return NIM_FALSE;
}

N_INLINE(NB8, _Qlengc_div_ul_overflow)(unsigned long int a, unsigned long int b, unsigned long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE;
  }
  *res = a / b;
  return NIM_FALSE;
}

N_INLINE(NB8, _Qlengc_mod_sll_overflow)(long long int a, long long int b, long long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE;
  }
  if (a == (long long int)(((unsigned long long int)1) << (sizeof(long long int) * 8 - 1)) && b == -1) {
    *res = 0;
    return NIM_TRUE;
  }
  *res = a % b;
  return NIM_FALSE;
}

N_INLINE(NB8, _Qlengc_mod_sl_overflow)(long int a, long int b, long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE;
  }
  if (a == (long int)(((unsigned long int)1) << (sizeof(long int) * 8 - 1)) && b == -1) {
    *res = 0;
    return NIM_TRUE;
  }
  *res = a % b;
  return NIM_FALSE;
}

N_INLINE(NB8, _Qlengc_mod_ull_overflow)(unsigned long long int a, unsigned long long int b, unsigned long long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE;
  }
  *res = a % b;
  return NIM_FALSE;
}

N_INLINE(NB8, _Qlengc_mod_ul_overflow)(unsigned long int a, unsigned long int b, unsigned long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE;
  }
  *res = a % b;
  return NIM_FALSE;
}
#include <string.h>
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct CoroutineBase_0_sysvq0asl CoroutineBase_0_sysvq0asl;
typedef struct Continuation_0_sysvq0asl Continuation_0_sysvq0asl;
typedef struct Join_0_sysvq0asl Join_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct Trunk_0_sysvq0asl Trunk_0_sysvq0asl;
typedef struct LLChunk_0_sysvq0asl LLChunk_0_sysvq0asl;
typedef struct AvlNode_0_sysvq0asl AvlNode_0_sysvq0asl;
typedef struct FreeCell_0_sysvq0asl FreeCell_0_sysvq0asl;
typedef struct RegionHandle_0_sysvq0asl RegionHandle_0_sysvq0asl;
typedef struct SmallChunk_0_sysvq0asl SmallChunk_0_sysvq0asl;
typedef struct BigChunk_0_sysvq0asl BigChunk_0_sysvq0asl;
typedef struct HeapLinks_0_sysvq0asl HeapLinks_0_sysvq0asl;
typedef struct RootObj_0_sysvq0asl RootObj_0_sysvq0asl;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct RootObj_0_sysvq0asl{
  Rtti_0_sysvq0asl* vt_00;}
RootObj_0_sysvq0asl;
typedef N_NIMCALL_PTR(Continuation_0_sysvq0asl,  X60Qt_0_IAptrSX43oroutineX42ase0sysvq0aslZSX43ontinuation0R22AnimcallZAfalseZAR61_sysvq0asl)(CoroutineBase_0_sysvq0asl*);
typedef struct Continuation_0_sysvq0asl{
  X60Qt_0_IAptrSX43oroutineX42ase0sysvq0aslZSX43ontinuation0R22AnimcallZAfalseZAR61_sysvq0asl fn_0;
  CoroutineBase_0_sysvq0asl* env_0;}
Continuation_0_sysvq0asl;
typedef struct CoroutineBase_0_sysvq0asl{
  RootObj_0_sysvq0asl Q;
  Continuation_0_sysvq0asl caller_0;
  CoroutineBase_0_sysvq0asl* callee_0;}
CoroutineBase_0_sysvq0asl;
typedef struct iterAdvanceX60Qcoro_0_sysvq0asl{
  CoroutineBase_0_sysvq0asl Q;
  Join_0_sysvq0asl* jX60Qf_0_sysvq0asl;}
iterAdvanceX60Qcoro_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct X60Qt_0_IAarrayAcS8ZS20_sysvq0asl{
  NC8 a[IL64(20)];}
X60Qt_0_IAarrayAcS8ZS20_sysvq0asl;
typedef struct NumBuffer_0_sysvq0asl{
  X60Qt_0_IAarrayAcS8ZS20_sysvq0asl buf_0;}
NumBuffer_0_sysvq0asl;
typedef struct X60Qt_0_IAarrayAuS64ZS8_sysvq0asl{
  NU64 a[IL64(8)];}
X60Qt_0_IAarrayAuS64ZS8_sysvq0asl;
typedef struct Trunk_0_sysvq0asl{
  Trunk_0_sysvq0asl* next_0;
  NI64 key_0;
  X60Qt_0_IAarrayAuS64ZS8_sysvq0asl bits_0;}
Trunk_0_sysvq0asl;
typedef struct X60Qt_0_IAarrayAptrSX54runk0sysvq0aslZS256_sysvq0asl{
  Trunk_0_sysvq0asl* a[IL64(256)];}
X60Qt_0_IAarrayAptrSX54runk0sysvq0aslZS256_sysvq0asl;
typedef struct IntSet_0_sysvq0asl{
  X60Qt_0_IAarrayAptrSX54runk0sysvq0aslZS256_sysvq0asl data_0;}
IntSet_0_sysvq0asl;
typedef struct LLChunk_0_sysvq0asl{
  NI64 size_0;
  NI64 acc_0;
  LLChunk_0_sysvq0asl* next_0;}
LLChunk_0_sysvq0asl;
typedef struct X60Qt_0_IAarrayAptrSX41vlX4eode0sysvq0aslZS2_sysvq0asl{
  AvlNode_0_sysvq0asl* a[IL64(2)];}
X60Qt_0_IAarrayAptrSX41vlX4eode0sysvq0aslZS2_sysvq0asl;
typedef struct AvlNode_0_sysvq0asl{
  X60Qt_0_IAarrayAptrSX41vlX4eode0sysvq0aslZS2_sysvq0asl link_0;
  NI64 key_0;
  NI64 upperBound_0;
  NI64 level_0;}
AvlNode_0_sysvq0asl;
typedef struct FreeCell_0_sysvq0asl{
  FreeCell_0_sysvq0asl* next_0;
  NI64 alignment_0;}
FreeCell_0_sysvq0asl;
typedef struct BaseChunk_0_sysvq0asl{
  NI64 prevSize_0;
  NI64 size_0;
  RegionHandle_0_sysvq0asl* owner_0;}
BaseChunk_0_sysvq0asl;
typedef struct SmallChunk_0_sysvq0asl{
  BaseChunk_0_sysvq0asl Q;
  SmallChunk_0_sysvq0asl* next_0;
  SmallChunk_0_sysvq0asl* prev_0;
  FreeCell_0_sysvq0asl* freeList_0;
  NI32 free_0;
  NU32 acc_0;
  NI32 foreignCells_0;
  NI32 chunkAlignOff_0;
   NIM_ALIGN(16)NU8 data_0[];}
SmallChunk_0_sysvq0asl;
typedef struct BigChunk_0_sysvq0asl{
  BaseChunk_0_sysvq0asl Q;
  BigChunk_0_sysvq0asl* next_0;
  BigChunk_0_sysvq0asl* prev_0;
   NIM_ALIGN(16)NU8 data_0[];}
BigChunk_0_sysvq0asl;
typedef struct X60Qt_0_IAtupleAptrSX42igX43hunk0sysvq0aslZAiS64_sysvq0asl{
  BigChunk_0_sysvq0asl* fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleAptrSX42igX43hunk0sysvq0aslZAiS64_sysvq0asl;
typedef struct X60Qt_0_IAarrayAtupleAptrSX42igX43hunk0sysvq0aslZAiS64ZZS30_sysvq0asl{
  X60Qt_0_IAtupleAptrSX42igX43hunk0sysvq0aslZAiS64_sysvq0asl a[IL64(30)];}
X60Qt_0_IAarrayAtupleAptrSX42igX43hunk0sysvq0aslZAiS64ZZS30_sysvq0asl;
typedef struct HeapLinks_0_sysvq0asl{
  NI64 count_0;
  X60Qt_0_IAarrayAtupleAptrSX42igX43hunk0sysvq0aslZAiS64ZZS30_sysvq0asl chunks_0;
  HeapLinks_0_sysvq0asl* next_0;}
HeapLinks_0_sysvq0asl;
typedef struct X60Qt_0_IAarrayAptrSX53mallX43hunk0sysvq0aslZS256_sysvq0asl{
  SmallChunk_0_sysvq0asl* a[IL64(256)];}
X60Qt_0_IAarrayAptrSX53mallX43hunk0sysvq0aslZS256_sysvq0asl;
typedef struct X60Qt_0_IAarrayAuS32ZS24_sysvq0asl{
  NU32 a[IL64(24)];}
X60Qt_0_IAarrayAuS32ZS24_sysvq0asl;
typedef struct X60Qt_0_IAarrayAptrSX42igX43hunk0sysvq0aslZS32_sysvq0asl{
  BigChunk_0_sysvq0asl* a[IL64(32)];}
X60Qt_0_IAarrayAptrSX42igX43hunk0sysvq0aslZS32_sysvq0asl;
typedef struct X60Qt_0_IAarrayAR0AptrSX42igX43hunk0sysvq0aslZS32ZS24_sysvq0asl{
  X60Qt_0_IAarrayAptrSX42igX43hunk0sysvq0aslZS32_sysvq0asl a[IL64(24)];}
X60Qt_0_IAarrayAR0AptrSX42igX43hunk0sysvq0aslZS32ZS24_sysvq0asl;
typedef struct MemRegion_0_sysvq0asl{
  RegionHandle_0_sysvq0asl* regionHandle_0;
  X60Qt_0_IAarrayAptrSX53mallX43hunk0sysvq0aslZS256_sysvq0asl freeSmallChunks_0;
  NU32 flBitmap_0;
  X60Qt_0_IAarrayAuS32ZS24_sysvq0asl slBitmap_0;
  X60Qt_0_IAarrayAR0AptrSX42igX43hunk0sysvq0aslZS32ZS24_sysvq0asl matrix_0;
  LLChunk_0_sysvq0asl* llmem_0;
  NI64 currMem_0;
  NI64 maxMem_0;
  NI64 freeMem_0;
  NI64 occ_0;
  NI64 lastSize_0;
  BigChunk_0_sysvq0asl* sharedFreeListBigChunks_0;
  IntSet_0_sysvq0asl chunkStarts_0;
  NB8 lockActive_0;
  NB8 locked_0;
  NB8 blockChunkSizeIncrease_0;
  NI64 nextChunkSize_0;
  HeapLinks_0_sysvq0asl heapLinks_0;}
MemRegion_0_sysvq0asl;
typedef struct X60Qt_0_IAarrayAptrSX46reeX43ell0sysvq0aslZS256_sysvq0asl{
  FreeCell_0_sysvq0asl* a[IL64(256)];}
X60Qt_0_IAarrayAptrSX46reeX43ell0sysvq0aslZS256_sysvq0asl;
typedef struct RegionHandle_0_sysvq0asl{
  X60Qt_0_IAarrayAptrSX46reeX43ell0sysvq0aslZS256_sysvq0asl sharedFreeLists_0;
  BigChunk_0_sysvq0asl* sharedFreeListBigChunks_0;
  MemRegion_0_sysvq0asl region_0;
  RegionHandle_0_sysvq0asl* next_0;}
RegionHandle_0_sysvq0asl;
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
typedef struct Single_0_sysvq0asl{
  NU32 bits_0;}
Single_0_sysvq0asl;
typedef struct FloatingDecimal32_0_sysvq0asl{
  NU32 digits_0;
  NI64 exponent_0;}
FloatingDecimal32_0_sysvq0asl;
typedef struct Double_0_sysvq0asl{
  NU64 bits_0;}
Double_0_sysvq0asl;
typedef struct uint64x2_0_sysvq0asl{
  NU64 hi_0;
  NU64 lo_0;}
uint64x2_0_sysvq0asl;
typedef struct MulCmp_0_sysvq0asl{
  NU64 mul_0;
  NU64 cmp_0;}
MulCmp_0_sysvq0asl;
typedef struct FloatingDecimal64_0_sysvq0asl{
  NU64 significand_0;
  NI64 exponent_0;}
FloatingDecimal64_0_sysvq0asl;
typedef NU8 ErrorCode_0_sysvq0asl;

#define Success_0_sysvq0asl ((NU8)IL64(0))
#define OverflowError_0_sysvq0asl ((NU8)IL64(1))
#define Failure_0_sysvq0asl ((NU8)IL64(2))
#define BugError_0_sysvq0asl ((NU8)IL64(3))
#define IndexError_0_sysvq0asl ((NU8)IL64(4))
#define RangeError_0_sysvq0asl ((NU8)IL64(5))
#define OverlapError_0_sysvq0asl ((NU8)IL64(6))
#define SyntaxError_0_sysvq0asl ((NU8)IL64(7))
#define OutOfMemError_0_sysvq0asl ((NU8)IL64(8))
#define DiskFullError_0_sysvq0asl ((NU8)IL64(9))
#define StackOverflow_0_sysvq0asl ((NU8)IL64(10))
#define IOError_0_sysvq0asl ((NU8)IL64(11))
#define ValueError_0_sysvq0asl ((NU8)IL64(12))
#define KeyError_0_sysvq0asl ((NU8)IL64(13))
#define EndOfStreamError_0_sysvq0asl ((NU8)IL64(14))
#define SkipError_0_sysvq0asl ((NU8)IL64(15))
#define FullError_0_sysvq0asl ((NU8)IL64(16))
#define EmptyError_0_sysvq0asl ((NU8)IL64(17))
#define BusyError_0_sysvq0asl ((NU8)IL64(18))
#define DeadResource_0_sysvq0asl ((NU8)IL64(19))
#define ResourceExhaustedError_0_sysvq0asl ((NU8)IL64(20))
#define DescriptorExhaustedError_0_sysvq0asl ((NU8)IL64(21))
#define PermissionDenied_0_sysvq0asl ((NU8)IL64(22))
#define RetryError_0_sysvq0asl ((NU8)IL64(23))
#define TimeoutError_0_sysvq0asl ((NU8)IL64(24))
#define InterruptedError_0_sysvq0asl ((NU8)IL64(25))
#define DeadlockError_0_sysvq0asl ((NU8)IL64(26))
#define LockedError_0_sysvq0asl ((NU8)IL64(27))
#define FormatMismatch_0_sysvq0asl ((NU8)IL64(28))
#define AlreadyConnected_0_sysvq0asl ((NU8)IL64(29))
#define AddressNotAvailable_0_sysvq0asl ((NU8)IL64(30))
#define AddressFamilyUnsupported_0_sysvq0asl ((NU8)IL64(31))
#define BadOperation_0_sysvq0asl ((NU8)IL64(32))
#define AbortedOperation_0_sysvq0asl ((NU8)IL64(33))
#define UnimplementedOperation_0_sysvq0asl ((NU8)IL64(34))
#define AlreadyInProgress_0_sysvq0asl ((NU8)IL64(35))
#define NameTooLong_0_sysvq0asl ((NU8)IL64(36))
#define NameExists_0_sysvq0asl ((NU8)IL64(37))
#define NameNotFound_0_sysvq0asl ((NU8)IL64(38))
#define ContentTooLong_0_sysvq0asl ((NU8)IL64(39))
#define BadDescriptor_0_sysvq0asl ((NU8)IL64(40))
#define BadExecutable_0_sysvq0asl ((NU8)IL64(41))
#define BadLink_0_sysvq0asl ((NU8)IL64(42))
#define BadProtocol_0_sysvq0asl ((NU8)IL64(43))
#define ProtocolError_0_sysvq0asl ((NU8)IL64(44))
#define ReadonlyProtection_0_sysvq0asl ((NU8)IL64(45))
#define SegFault_0_sysvq0asl ((NU8)IL64(46))
#define DiskCorruption_0_sysvq0asl ((NU8)IL64(47))
#define Disconnected_0_sysvq0asl ((NU8)IL64(48))
#define RefusedConnection_0_sysvq0asl ((NU8)IL64(49))
#define UnreachableHost_0_sysvq0asl ((NU8)IL64(50))
#define UnrecoverableState_0_sysvq0asl ((NU8)IL64(51))
#define AuthenticationRequired_0_sysvq0asl ((NU8)IL64(52))
#define RedirectError_0_sysvq0asl ((NU8)IL64(53))
#define Reserved1_0_sysvq0asl ((NU8)IL64(54))
#define Reserved2_0_sysvq0asl ((NU8)IL64(55))
#define Reserved3_0_sysvq0asl ((NU8)IL64(56))
#define Reserved4_0_sysvq0asl ((NU8)IL64(57))
#define Reserved5_0_sysvq0asl ((NU8)IL64(58))
#define Reserved6_0_sysvq0asl ((NU8)IL64(59))
#define Reserved7_0_sysvq0asl ((NU8)IL64(60))
#define Reserved8_0_sysvq0asl ((NU8)IL64(61))
#define Reserved9_0_sysvq0asl ((NU8)IL64(62))
typedef struct Join_0_sysvq0asl{
  CoroutineBase_0_sysvq0asl Q;
  NI64 done_0;
  Continuation_0_sysvq0asl resume_0;}
Join_0_sysvq0asl;
typedef NU8 TypeOfMode_0_sysvq0asl;

#define typeOfProc_0_sysvq0asl ((NU8)IL64(0))
#define typeOfIter_0_sysvq0asl ((NU8)IL64(1))
typedef struct Exception_0_sysvq0asl{
  RootObj_0_sysvq0asl Q;
  string_0_sysvq0asl msg_0;}
Exception_0_sysvq0asl;
typedef struct openArray_0_Ijk0jkw1_sysvq0asl{
  NC8* a_0;
  NI64 len_0;}
openArray_0_Ijk0jkw1_sysvq0asl;
typedef struct HSlice_0_I6e0t4q1_sysvq0asl{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I6e0t4q1_sysvq0asl;
typedef struct HSlice_0_Ii5kgy01_sysvq0asl{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_Ii5kgy01_sysvq0asl;
typedef struct X60Qt_0_IArefSX52ootX4fbj0sysvq0asl_sysvq0asl{
  NI r_00;
  RootObj_0_sysvq0asl d_00;}
X60Qt_0_IArefSX52ootX4fbj0sysvq0asl_sysvq0asl;
typedef struct X60Qt_0_IAarrayAcS8ZS200_sysvq0asl{
  NC8 a[IL64(200)];}
X60Qt_0_IAarrayAcS8ZS200_sysvq0asl;
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl)(void);
typedef struct X60Qt_0_IAarrayAiS8ZS256_sysvq0asl{
  NI8 a[IL64(256)];}
X60Qt_0_IAarrayAiS8ZS256_sysvq0asl;
typedef struct X60Qt_0_IAarrayAuS8ZS256_sysvq0asl{
  NU8 a[IL64(256)];}
X60Qt_0_IAarrayAuS8ZS256_sysvq0asl;
typedef struct X60Qt_0_IAtupleArangetypeAiS64ZS0S23ZAR6AiS64ZS0S31_sysvq0asl{
  NI64 fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleArangetypeAiS64ZS0S23ZAR6AiS64ZS0S31_sysvq0asl;
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
typedef struct X60Qt_0_IAarrayAiS8ZS100_sysvq0asl{
  NI8 a[IL64(100)];}
X60Qt_0_IAarrayAiS8ZS100_sysvq0asl;
typedef struct X60Qt_0_IAarrayAuS64ZS77_sysvq0asl{
  NU64 a[IL64(77)];}
X60Qt_0_IAarrayAuS64ZS77_sysvq0asl;
typedef struct X60Qt_0_IAarraySuint64x20sysvq0aslS619_sysvq0asl{
  uint64x2_0_sysvq0asl a[IL64(619)];}
X60Qt_0_IAarraySuint64x20sysvq0aslS619_sysvq0asl;
typedef struct X60Qt_0_IAarraySX4dulX43mp0sysvq0aslS25_sysvq0asl{
  MulCmp_0_sysvq0asl a[IL64(25)];}
X60Qt_0_IAarraySX4dulX43mp0sysvq0aslS25_sysvq0asl;
typedef struct X60Qt_0_IAarrayAcS8ZS16_sysvq0asl{
  NC8 a[IL64(16)];}
X60Qt_0_IAarrayAcS8ZS16_sysvq0asl;
typedef struct X60Qt_0_IAarrayAcS8ZS65_sysvq0asl{
  NC8 a[IL64(65)];}
X60Qt_0_IAarrayAcS8ZS65_sysvq0asl;
typedef N_NIMCALL_PTR(Continuation_0_sysvq0asl,  X60Qt_0_ISX43ontinuation0sysvq0aslSR0AnimcallZAfalseZAR37_sysvq0asl)(Continuation_0_sysvq0asl);
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAptrSX43oroutineX42ase0sysvq0aslZSEAnimcallZAfalseZAR44_sysvq0asl)(CoroutineBase_0_sysvq0asl*);
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX43oroutineX42ase0sysvq0aslSEAnimcallZAfalseZAR39_sysvq0asl)(CoroutineBase_0_sysvq0asl*);
typedef struct X60Qt_0_IArefSX45xception0sysvq0asl_sysvq0asl{
  NI r_00;
  Exception_0_sysvq0asl d_00;}
X60Qt_0_IArefSX45xception0sysvq0asl_sysvq0asl;
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX52ootX4fbj0sysvq0aslSEAnimcallZAfalseZAR33_sysvq0asl)(RootObj_0_sysvq0asl*);
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX45xception0sysvq0aslSEAnimcallZAfalseZAR33_sysvq0asl)(Exception_0_sysvq0asl*);
int cKill_0_sysvq0asl(int pid_0, int sig_0) __asm__(NIM_ASM_PREFIX "kill");
int cGetpid_0_sysvq0asl(void) __asm__(NIM_ASM_PREFIX "getpid");
void __attribute__((noreturn)) cExitSys_0_sysvq0asl(int code_0) __asm__(NIM_ASM_PREFIX "_exit");
void* mmap_0_sysvq0asl(void* adr_0, size_t len_2, int prot_0, int flags_0, int fildes_0, NI64 off_0) __asm__(NIM_ASM_PREFIX "mmap");
NC8* beginStore_0_sysvq0asl(string_0_sysvq0asl* s_55, NI64 newLen_9, NI64 start_2);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
static inline NB8 arcIsUnique_0_sysvq0asl(NI64* memLoc_2);
NI64 cWriteErr_0_sysvq0asl(int fd_0, void* buf_3, NU64 n_8) __asm__(NIM_ASM_PREFIX "write");
void* dlopen_0_sysvq0asl(NC8* path_1, int mode_0) __asm__(NIM_ASM_PREFIX "dlopen");
void* dlsym_0_sysvq0asl(void* lib_1, NC8* name_2) __asm__(NIM_ASM_PREFIX "dlsym");
static inline void listAdd_0_Ik4wxhz_sysvq0asl(SmallChunk_0_sysvq0asl** head_5, SmallChunk_0_sysvq0asl* c_44);
static inline void listRemove_0_Ibzev091_sysvq0asl(SmallChunk_0_sysvq0asl** head_6, SmallChunk_0_sysvq0asl* c_45);
N_NOINLINE void raiseIndexError3_0_Ice8haj1_sysvq0asl(NI64 i_78, NI64 a_93, NI64 b_40);
N_NOINLINE void raiseIndexError3_0_Ils6gq61_sysvq0asl(NU64 i_79, NU64 a_94, NU64 b_41);
LongString_0_sysvq0asl const strlit_0_I9024032308402855447_sysvq0asl = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "invalid object conversion: "}
;
LongString_0_sysvq0asl const strlit_0_I9539980964424671541_sysvq0asl = {
  .fullLen_0 = IL64(35), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "cannot dispatch; dispatcher is nil\012"}
;
LongString_0_sysvq0asl const strlit_0_I2663137925592283371_sysvq0asl = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "could not load: "}
;
LongString_0_sysvq0asl const strlit_0_I6398979095736880414_sysvq0asl = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "could not import: "}
;
LongString_0_sysvq0asl const strlit_0_I7354798776596304623_sysvq0asl = {
  .fullLen_0 = IL64(21), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "index out of bounds: "}
;
X60Qt_0_IAarrayAcS8ZS200_sysvq0asl const DecimalPairs_0_sysvq0asl = {
  .a = {
    (NC8)'0', (NC8)'0', (NC8)'0', (NC8)'1', (NC8)'0', (NC8)'2', (NC8)'0', (NC8)'3', (NC8)'0', (NC8)'4', (NC8)'0', (NC8)'5', (NC8)'0', (NC8)'6', (NC8)'0', (NC8)'7', (NC8)'0', (NC8)'8', (NC8)'0', (NC8)'9', (NC8)'1', (NC8)'0', (NC8)'1', (NC8)'1', (NC8)'1', (NC8)'2', (NC8)'1', (NC8)'3', (NC8)'1', (NC8)'4', (NC8)'1', (NC8)'5', (NC8)'1', (NC8)'6', (NC8)'1', (NC8)'7', (NC8)'1', (NC8)'8', (NC8)'1', (NC8)'9', (NC8)'2', (NC8)'0', (NC8)'2', (NC8)'1', (NC8)'2', (NC8)'2', (NC8)'2', (NC8)'3', (NC8)'2', (NC8)'4', (NC8)'2', (NC8)'5', (NC8)'2', (NC8)'6', (NC8)'2', (NC8)'7', (NC8)'2', (NC8)'8', (NC8)'2', (NC8)'9', (NC8)'3', (NC8)'0', (NC8)'3', (NC8)'1', (NC8)'3', (NC8)'2', (NC8)'3', (NC8)'3', (NC8)'3', (NC8)'4', (NC8)'3', (NC8)'5', (NC8)'3', (NC8)'6', (NC8)'3', (NC8)'7', (NC8)'3', (NC8)'8', (NC8)'3', (NC8)'9', (NC8)'4', (NC8)'0', (NC8)'4', (NC8)'1', (NC8)'4', (NC8)'2', (NC8)'4', (NC8)'3', (NC8)'4', (NC8)'4', (NC8)'4', (NC8)'5', (NC8)'4', (NC8)'6', (NC8)'4', (NC8)'7', (NC8)'4', (NC8)'8', (NC8)'4', (NC8)'9', (NC8)'5', (NC8)'0', (NC8)'5', (NC8)'1', (NC8)'5', (NC8)'2', (NC8)'5', (NC8)'3', (NC8)'5', (NC8)'4', (NC8)'5', (NC8)'5', (NC8)'5', (NC8)'6', (NC8)'5', (NC8)'7', (NC8)'5', (NC8)'8', (NC8)'5', (NC8)'9', (NC8)'6', (NC8)'0', (NC8)'6', (NC8)'1', (NC8)'6', (NC8)'2', (NC8)'6', (NC8)'3', (NC8)'6', (NC8)'4', (NC8)'6', (NC8)'5', (NC8)'6', (NC8)'6', (NC8)'6', (NC8)'7', (NC8)'6', (NC8)'8', (NC8)'6', (NC8)'9', (NC8)'7', (NC8)'0', (NC8)'7', (NC8)'1', (NC8)'7', (NC8)'2', (NC8)'7', (NC8)'3', (NC8)'7', (NC8)'4', (NC8)'7', (NC8)'5', (NC8)'7', (NC8)'6', (NC8)'7', (NC8)'7', (NC8)'7', (NC8)'8', (NC8)'7', (NC8)'9', (NC8)'8', (NC8)'0', (NC8)'8', (NC8)'1', (NC8)'8', (NC8)'2', (NC8)'8', (NC8)'3', (NC8)'8', (NC8)'4', (NC8)'8', (NC8)'5', (NC8)'8', (NC8)'6', (NC8)'8', (NC8)'7', (NC8)'8', (NC8)'8', (NC8)'8', (NC8)'9', (NC8)'9', (NC8)'0', (NC8)'9', (NC8)'1', (NC8)'9', (NC8)'2', (NC8)'9', (NC8)'3', (NC8)'9', (NC8)'4', (NC8)'9', (NC8)'5', (NC8)'9', (NC8)'6', (NC8)'9', (NC8)'7', (NC8)'9', (NC8)'8', (NC8)'9', (NC8)'9'}}
;
X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl gExitFlush_0_sysvq0asl;
X60Qt_0_IAarrayAiS8ZS256_sysvq0asl const fsLookupTable_0_sysvq0asl = {
  .a = {
    ((NI8)IL64(-1)), ((NI8)IL64(0)), ((NI8)IL64(1)), ((NI8)IL64(1)), ((NI8)IL64(2)), ((NI8)IL64(2)), ((NI8)IL64(2)), ((NI8)IL64(2)), ((NI8)IL64(3)), ((NI8)IL64(3)), ((NI8)IL64(3)), ((NI8)IL64(3)), ((NI8)IL64(3)), ((NI8)IL64(3)), ((NI8)IL64(3)), ((NI8)IL64(3)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7))}}
;
RegionHandle_0_sysvq0asl* regionPool_0_sysvq0asl;
NI64 regionPoolLock_0_sysvq0asl;
__thread MemRegion_0_sysvq0asl allocator_0_sysvq0asl;
__thread NI64 missingBytes_0_sysvq0asl;
X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
__thread X60Qt_0_IArefSX45xception0sysvq0asl_sysvq0asl* exc_0_sysvq0asl;
NB8 X60QiniGuard_0_sysvq0asl;
static inline NI64 min_3_sysvq0asl(NI64 x_210, NI64 y_163){
  NI64 result_10;
  if (x_210 <= y_163){
    {
      return x_210;}}
  result_10 = y_163;
  return result_10;}
static inline NI64 max_3_sysvq0asl(NI64 x_217, NI64 y_170){
  NI64 result_21;
  if (y_170 <= x_217){
    {
      return x_217;}}
  result_21 = y_170;
  return result_21;}
NI64 fmtInner_0_sysvq0asl(NU64 x_233, X60Qt_0_IAarrayAcS8ZS20_sysvq0asl* buf_0){
  NI64 result_29;
  NI64 offset_1 = ((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
  NU64 remain_0 = x_233;
  while (NIM_TRUE){
    {
      if ((!(IL64(4) <= offset_1))){
        goto XC2QXB4Qcl_5;}
      XC2QXB4Qcz_6: ;
      if ((!(((NU64)999ull) < remain_0))){
        goto XC2QXB4Qcl_5;}
      XC2QXB4Qct_3: ;
      {
        offset_1 = ((NI64)(offset_1 - IL64(4)));
        NU64 quad_0 = ((NU64)(remain_0 % ((NU64)10000ull)));
        remain_0 = ((NU64)(remain_0 / ((NU64)10000ull)));
        NI64 pair1_0 = ((NI64)((NU64)(quad_0 / ((NU64)100ull))));
        NI64 pair2_0 = ((NI64)((NU64)(quad_0 % ((NU64)100ull))));
        (*buf_0).a[((NI64)(offset_1 + IL64(0)))] = DecimalPairs_0_sysvq0asl.a[((NI64)(((NI64)(pair1_0 * IL64(2))) + IL64(0)))];
        (*buf_0).a[((NI64)(offset_1 + IL64(1)))] = DecimalPairs_0_sysvq0asl.a[((NI64)(((NI64)(pair1_0 * IL64(2))) + IL64(1)))];
        (*buf_0).a[((NI64)(offset_1 + IL64(2)))] = DecimalPairs_0_sysvq0asl.a[((NI64)(((NI64)(pair2_0 * IL64(2))) + IL64(0)))];
        (*buf_0).a[((NI64)(offset_1 + IL64(3)))] = DecimalPairs_0_sysvq0asl.a[((NI64)(((NI64)(pair2_0 * IL64(2))) + IL64(1)))];}
      goto XC2QXB4Qce_4;
      XC2QXB4Qcl_5: ;
      {
        goto XC2QXB4Qlx_1;}
      XC2QXB4Qce_4: ;}}
  XC2QXB4Qlx_1: ;
  if ((!(IL64(2) <= offset_1))){
    goto XC2QXB4Qce_8;}
  XC2QXB4Qcz_9: ;
  if ((!(((NU64)9ull) < remain_0))){
    goto XC2QXB4Qce_8;}
  XC2QXB4Qct_7: ;
  {
    offset_1 = ((NI64)(offset_1 - IL64(2)));
    NI64 pair_0 = ((NI64)((NU64)(remain_0 % ((NU64)100ull))));
    remain_0 = ((NU64)(remain_0 / ((NU64)100ull)));
    (*buf_0).a[((NI64)(offset_1 + IL64(0)))] = DecimalPairs_0_sysvq0asl.a[((NI64)(((NI64)(pair_0 * IL64(2))) + IL64(0)))];
    (*buf_0).a[((NI64)(offset_1 + IL64(1)))] = DecimalPairs_0_sysvq0asl.a[((NI64)(((NI64)(pair_0 * IL64(2))) + IL64(1)))];}
  XC2QXB4Qce_8: ;
  if ((!(IL64(1) <= offset_1))){
    goto XC2QXB4Qce_11;}
  XC2QXB4Qcz_12: ;
  if ((!(remain_0 == ((NU64)0ull)))){
    goto XC2QXB4Qct_10;}
  XC2QXB4Qcz_13: ;
  if ((!(x_233 == ((NU64)0ull)))){
    goto XC2QXB4Qce_11;}
  XC2QXB4Qct_10: ;
  {
    offset_1 = ((NI64)(offset_1 - IL64(1)));
    NI64 last_4 = ((NI64)((NU64)(remain_0 & ((NU64)15ull))));
    (*buf_0).a[offset_1] = DecimalPairs_0_sysvq0asl.a[((NI64)(((NI64)(last_4 * IL64(2))) + IL64(1)))];}
  XC2QXB4Qce_11: ;
  result_29 = offset_1;
  return result_29;}
string_0_sysvq0asl dollarQ_1_sysvq0asl(NI64 x_239){
  string_0_sysvq0asl result_33;
  {
    {
      (*(&result_33)).bytes_0 = ((NU64)IL64(0));
      returnLabelX60Qh_218: ;}}
  result_33 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  {
    {
      NumBuffer_0_sysvq0asl bufX60Qh_221;
      openArray_0_Ijk0jkw1_sysvq0asl X60QxX60Qh_222;
      {
        {
          NU64 X60QxX60Qh_227;
          if (x_239 < IL64(0)){
            {
              X60QxX60Qh_227 = ((NU64)(((NU64)0ull) - ((NU64)x_239)));}}
          else {
            {
              X60QxX60Qh_227 = ((NU64)x_239);}}
          NU64 magnitudeX60Qh_228 = X60QxX60Qh_227;
          NI64 offsetX60Qh_229 = fmtInner_0_sysvq0asl(magnitudeX60Qh_228, (&(*(&bufX60Qh_221)).buf_0));
          if ((!(x_239 < IL64(0)))){
            goto XC2QXB4QceX60Qh_232;}
          XC2QXB4QczX60Qh_230: ;
          if ((!(IL64(1) <= offsetX60Qh_229))){
            goto XC2QXB4QceX60Qh_232;}
          XC2QXB4QctX60Qh_231: ;
          {
            offsetX60Qh_229 = ((NI64)(offsetX60Qh_229 - IL64(1)));
            (*(&bufX60Qh_221)).buf_0.a[offsetX60Qh_229] = (NC8)'-';}
          XC2QXB4QceX60Qh_232: ;
          openArray_0_Ijk0jkw1_sysvq0asl X60QxX60Qh_233;
          {
            X60Qt_0_IAarrayAcS8ZS20_sysvq0asl* xX60Qh_235 = (&(*(&bufX60Qh_221)).buf_0);
            {
              if (((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)){
                {
                  X60QxX60Qh_233 = (openArray_0_Ijk0jkw1_sysvq0asl){
                    .a_0 = NIM_NIL, .len_0 = IL64(0)}
                  ;}}
              else {
                {
                  X60QxX60Qh_233 = (openArray_0_Ijk0jkw1_sysvq0asl){
                    .a_0 = ((NC8*)(&(*xX60Qh_235))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
                  ;}}
              returnLabelX60Qh_237: ;}}
          {
            NI64 lastX60Qh_240 = ((NI64)(((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) - IL64(1)));
            {
              NI64 X60QxX60Qh_242;
              {
                {
                  NI64 resultX60Qh_246;
                  if (lastX60Qh_240 < offsetX60Qh_229){
                    {
                      X60QxX60Qh_242 = IL64(0);
                      goto returnLabelX60Qh_248;}}
                  NU64 dX60Qh_247 = ((NU64)(((NU64)lastX60Qh_240) - ((NU64)offsetX60Qh_229)));
                  if (((NU64)((NI64)IL64(4611686018427387903))) <= dX60Qh_247){
                    {
                      oomHandler_0_sysvq0asl(((NI64)IL64(9223372036854775807)));
                      resultX60Qh_246 = IL64(0);}}
                  else {
                    {
                      resultX60Qh_246 = ((NI64)(((NI64)dX60Qh_247) + IL64(1)));}}
                  X60QxX60Qh_242 = resultX60Qh_246;
                  returnLabelX60Qh_248: ;}}
              X60QxX60Qh_222 = (openArray_0_Ijk0jkw1_sysvq0asl){
                .a_0 = ((NC8*)((NU64)(((NU64)X60QxX60Qh_233.a_0) + ((NU64)((NI64)(offsetX60Qh_229 * sizeof(NC8))))))), .len_0 = X60QxX60Qh_242}
              ;
              returnLabelX60Qh_243: ;}}
          returnLabelX60Qh_234: ;}}
      {
        {
          if (IL64(0) < X60QxX60Qh_222.len_0){
            {
              NI64 startX60Qh_251;
              {
                string_0_sysvq0asl sX60Qh_255 = (*(&result_33));
                {
                  {
                    NU64 bytesX60Qh_258 = sX60Qh_255.bytes_0;
                    {
                      startX60Qh_251 = ((NI64)((NU64)(bytesX60Qh_258 & 255ull)));
                      returnLabelX60Qh_260: ;}}
                  if (((NI64)IL64(14)) < startX60Qh_251){
                    {
                      startX60Qh_251 = (*sX60Qh_255.more_0).fullLen_0;}}
                  returnLabelX60Qh_257: ;}}
              NC8* X60QxX60Qh_252 = beginStore_0_sysvq0asl((&result_33), ((NI64)(startX60Qh_251 + X60QxX60Qh_222.len_0)), startX60Qh_251);
              NC8* X60QxX60Qh_253;
              {
                {
                  X60QxX60Qh_253 = (&X60QxX60Qh_222.a_0[IL64(0)]);
                  returnLabelX60Qh_264: ;}}
              {
                void* destX60Qh_265 = ((void*)X60QxX60Qh_252);
                void* srcX60Qh_266 = ((void*)(&(*X60QxX60Qh_253)));
                NI64 sizeX60Qh_267 = X60QxX60Qh_222.len_0;
                {
                  memcpy(destX60Qh_265, srcX60Qh_266, ((size_t)sizeX60Qh_267));
                  returnLabelX60Qh_268: ;}}
              if (startX60Qh_251 < ((NI64)IL64(7))){
                {
                  {
                    {
                      NI64 X60QxX60Qh_270;
                      {
                        NU64 bytesX60Qh_272 = (*(&result_33)).bytes_0;
                        {
                          X60QxX60Qh_270 = ((NI64)((NU64)(bytesX60Qh_272 & 255ull)));
                          returnLabelX60Qh_274: ;}}
                      if (((NI64)IL64(14)) < X60QxX60Qh_270){
                        {
                          {
                            void* destX60Qh_275 = ((void*)((NC8*)((NU64)(((NU64)(&(*(&result_33)).bytes_0)) + 1ull))));
                            void* srcX60Qh_276 = ((void*)(&(*(*(&result_33)).more_0).data_0[IL64(0)]));
                            NI64 sizeX60Qh_277 = ((NI64)IL64(7));
                            {
                              memcpy(destX60Qh_275, srcX60Qh_276, ((size_t)sizeX60Qh_277));
                              returnLabelX60Qh_278: ;}}}}
                      returnLabelX60Qh_271: ;}}}}}}
          returnLabelX60Qh_254: ;}}
      returnLabelX60Qh_223: ;}}
  return result_33;}
N_NIMCALL(void, nimNoopFlush_0_sysvq0asl)(void){
  }
static inline void setExitFlush_0_sysvq0asl(X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl p_0){
  gExitFlush_0_sysvq0asl = p_0;}
void nimFlushStdStreams(void){
  gExitFlush_0_sysvq0asl();}
void __attribute__((noreturn)) cAbort_0_sysvq0asl(void){
  gExitFlush_0_sysvq0asl();
  int X60Qx_14 = cGetpid_0_sysvq0asl();
  int X60Qx_15 = cKill_0_sysvq0asl(X60Qx_14, ((NI32)IL64(6)));
  cExitSys_0_sysvq0asl(((NI32)IL64(127)));}
static inline void copyMem_0_sysvq0asl(void* dest_4, void* src_3, NI64 size_3){
  memcpy(dest_4, src_3, ((size_t)size_3));}
static inline void zeroMem_0_sysvq0asl(void* dest_6, NI64 size_6){
  memset(dest_6, ((int)IL64(0)), ((size_t)size_6));}
N_NOINLINE void __attribute__((noreturn)) raiseOutOfMem_0_sysvq0asl(void){
  cAbort_0_sysvq0asl();}
static inline NI64 roundup_0_sysvq0asl(NI64 x_311, NI64 v_0){
  NI64 result_49;
  result_49 = ((NI64)(((NI64)(x_311 + ((NI64)(v_0 - IL64(1))))) & ((NI64) ~ ((NI64)(v_0 - IL64(1))))));
  return result_49;}
static inline void setBit_0_sysvq0asl(NI64 nr_0, NU32* dest_7){
  (*dest_7) = ((NU32)((*dest_7) | ((NU32)(((NU32)1ull) << ((NI64)(nr_0 & IL64(31)))))));}
static inline void clearBit_0_sysvq0asl(NI64 nr_1, NU32* dest_8){
  (*dest_8) = ((NU32)((*dest_8) & ((NU32) ~ ((NU32)(((NU32)1ull) << ((NI64)(nr_1 & IL64(31))))))));}
static inline void mappingSearch_0_sysvq0asl(NI64* r_0, NI64* fl_0, NI64* sl_0){
  NI64 X60Qx_22;
  {
    NU32 xX60Qh_387 = ((NU32)(*r_0));
    {
      NI64 X60QxX60Qh_389;
      if (xX60Qh_387 <= ((NU32)65535ull)){
        {
          NI64 X60QxX60Qh_390;
          if (xX60Qh_387 <= ((NU32)IL64(255))){
            {
              X60QxX60Qh_390 = IL64(0);}}
          else {
            {
              X60QxX60Qh_390 = IL64(8);}}
          X60QxX60Qh_389 = X60QxX60Qh_390;}}
      else {
        {
          NI64 X60QxX60Qh_391;
          if (xX60Qh_387 <= ((NU32)16777215ull)){
            {
              X60QxX60Qh_391 = IL64(16);}}
          else {
            {
              X60QxX60Qh_391 = IL64(24);}}
          X60QxX60Qh_389 = X60QxX60Qh_391;}}
      NI64 aX60Qh_392 = X60QxX60Qh_389;
      X60Qx_22 = ((NI64)(((NI64)fsLookupTable_0_sysvq0asl.a[((NU8)((NU32)(xX60Qh_387 >> aX60Qh_392)))]) + aX60Qh_392));
      returnLabelX60Qh_393: ;}}
  NI64 X60Qx_23;
  {
    NI64 xX60Qh_394 = ((NI64)(IL64(1) << ((NI64)(X60Qx_22 - ((NI64)IL64(5))))));
    NI64 vX60Qh_395 = ((NI64)IL64(4096));
    {
      X60Qx_23 = ((NI64)(((NI64)(xX60Qh_394 + ((NI64)(vX60Qh_395 - IL64(1))))) & ((NI64) ~ ((NI64)(vX60Qh_395 - IL64(1))))));
      returnLabelX60Qh_397: ;}}
  NI64 t_3 = ((NI64)(X60Qx_23 - IL64(1)));
  (*r_0) = ((NI64)((*r_0) + t_3));
  (*r_0) = ((NI64)((*r_0) & ((NI64) ~ t_3)));
  NI64 X60Qx_24;
  {
    NI64 yX60Qh_399 = ((NI64)IL64(1056964608));
    {
      NI64 resultX60Qh_400;
      if ((*r_0) <= yX60Qh_399){
        {
          X60Qx_24 = (*r_0);
          goto returnLabelX60Qh_401;}}
      resultX60Qh_400 = yX60Qh_399;
      X60Qx_24 = resultX60Qh_400;
      returnLabelX60Qh_401: ;}}
  (*r_0) = ((NI64)X60Qx_24);
  NI64 f_2;
  {
    NU32 xX60Qh_402 = ((NU32)(*r_0));
    {
      NI64 X60QxX60Qh_404;
      if (xX60Qh_402 <= ((NU32)65535ull)){
        {
          NI64 X60QxX60Qh_405;
          if (xX60Qh_402 <= ((NU32)IL64(255))){
            {
              X60QxX60Qh_405 = IL64(0);}}
          else {
            {
              X60QxX60Qh_405 = IL64(8);}}
          X60QxX60Qh_404 = X60QxX60Qh_405;}}
      else {
        {
          NI64 X60QxX60Qh_406;
          if (xX60Qh_402 <= ((NU32)16777215ull)){
            {
              X60QxX60Qh_406 = IL64(16);}}
          else {
            {
              X60QxX60Qh_406 = IL64(24);}}
          X60QxX60Qh_404 = X60QxX60Qh_406;}}
      NI64 aX60Qh_407 = X60QxX60Qh_404;
      f_2 = ((NI64)(((NI64)fsLookupTable_0_sysvq0asl.a[((NU8)((NU32)(xX60Qh_402 >> aX60Qh_407)))]) + aX60Qh_407));
      returnLabelX60Qh_408: ;}}
  NI64 s_91 = ((NI64)(((NI64)(((NI64)(*r_0)) >> ((NU64)((NI64)(f_2 - ((NI64)IL64(5))))))) - ((NI64)IL64(32))));
  (*fl_0) = ((NI64)(f_2 - ((NI64)IL64(6))));
  (*sl_0) = s_91;}
static inline X60Qt_0_IAtupleArangetypeAiS64ZS0S23ZAR6AiS64ZS0S31_sysvq0asl mappingInsert_0_sysvq0asl(NI64 r_1){
  X60Qt_0_IAtupleArangetypeAiS64ZS0S23ZAR6AiS64ZS0S31_sysvq0asl result_55;
  NI64 f_3;
  {
    NU32 xX60Qh_409 = ((NU32)r_1);
    {
      NI64 X60QxX60Qh_411;
      if (xX60Qh_409 <= ((NU32)65535ull)){
        {
          NI64 X60QxX60Qh_412;
          if (xX60Qh_409 <= ((NU32)IL64(255))){
            {
              X60QxX60Qh_412 = IL64(0);}}
          else {
            {
              X60QxX60Qh_412 = IL64(8);}}
          X60QxX60Qh_411 = X60QxX60Qh_412;}}
      else {
        {
          NI64 X60QxX60Qh_413;
          if (xX60Qh_409 <= ((NU32)16777215ull)){
            {
              X60QxX60Qh_413 = IL64(16);}}
          else {
            {
              X60QxX60Qh_413 = IL64(24);}}
          X60QxX60Qh_411 = X60QxX60Qh_413;}}
      NI64 aX60Qh_414 = X60QxX60Qh_411;
      f_3 = ((NI64)(((NI64)fsLookupTable_0_sysvq0asl.a[((NU8)((NU32)(xX60Qh_409 >> aX60Qh_414)))]) + aX60Qh_414));
      returnLabelX60Qh_415: ;}}
  NI64 s_92 = ((NI64)(((NI64)(((NI64)r_1) >> ((NU64)((NI64)(f_3 - ((NI64)IL64(5))))))) - ((NI64)IL64(32))));
  result_55 = (X60Qt_0_IAtupleArangetypeAiS64ZS0S23ZAR6AiS64ZS0S31_sysvq0asl){
    .fld_0 = ((NI64)((NI64)(f_3 - ((NI64)IL64(6))))), .fld_1 = ((NI64)s_92)}
  ;
  return result_55;}
static inline BigChunk_0_sysvq0asl* findSuitableBlock_0_sysvq0asl(MemRegion_0_sysvq0asl* a_9, NI64* fl_1, NI64* sl_1){
  BigChunk_0_sysvq0asl* result_56;
  NU32 tmp_2 = ((NU32)((*a_9).slBitmap_0.a[(*fl_1)] & ((NU32)(((NU32) ~ ((NU32)0ull)) << ((NI64)(*sl_1))))));
  result_56 = NIM_NIL;
  if ((!(tmp_2 == ((NU32)IL64(0))))){
    {
      NI64 s_93;
      {
        {
          {
            NU32 xX60Qh_419 = ((NU32)(tmp_2 & ((NU32)(((NU32) ~ tmp_2) + ((NU32)IL64(1))))));
            {
              NI64 X60QxX60Qh_421;
              if (xX60Qh_419 <= ((NU32)65535ull)){
                {
                  NI64 X60QxX60Qh_422;
                  if (xX60Qh_419 <= ((NU32)IL64(255))){
                    {
                      X60QxX60Qh_422 = IL64(0);}}
                  else {
                    {
                      X60QxX60Qh_422 = IL64(8);}}
                  X60QxX60Qh_421 = X60QxX60Qh_422;}}
              else {
                {
                  NI64 X60QxX60Qh_423;
                  if (xX60Qh_419 <= ((NU32)16777215ull)){
                    {
                      X60QxX60Qh_423 = IL64(16);}}
                  else {
                    {
                      X60QxX60Qh_423 = IL64(24);}}
                  X60QxX60Qh_421 = X60QxX60Qh_423;}}
              NI64 aX60Qh_424 = X60QxX60Qh_421;
              s_93 = ((NI64)(((NI64)fsLookupTable_0_sysvq0asl.a[((NU8)((NU32)(xX60Qh_419 >> aX60Qh_424)))]) + aX60Qh_424));
              returnLabelX60Qh_425: ;}}
          returnLabelX60Qh_418: ;}}
      (*sl_1) = s_93;
      result_56 = (*a_9).matrix_0.a[(*fl_1)].a[(*sl_1)];}}
  else {
    {
      NI64 f_4;
      {
        NU32 xX60Qh_426 = ((NU32)((*a_9).flBitmap_0 & ((NU32)(((NU32) ~ ((NU32)0ull)) << ((NI64)(((NI64)(*fl_1)) + IL64(1)))))));
        {
          {
            NU32 xX60Qh_429 = ((NU32)(xX60Qh_426 & ((NU32)(((NU32) ~ xX60Qh_426) + ((NU32)IL64(1))))));
            {
              NI64 X60QxX60Qh_431;
              if (xX60Qh_429 <= ((NU32)65535ull)){
                {
                  NI64 X60QxX60Qh_432;
                  if (xX60Qh_429 <= ((NU32)IL64(255))){
                    {
                      X60QxX60Qh_432 = IL64(0);}}
                  else {
                    {
                      X60QxX60Qh_432 = IL64(8);}}
                  X60QxX60Qh_431 = X60QxX60Qh_432;}}
              else {
                {
                  NI64 X60QxX60Qh_433;
                  if (xX60Qh_429 <= ((NU32)16777215ull)){
                    {
                      X60QxX60Qh_433 = IL64(16);}}
                  else {
                    {
                      X60QxX60Qh_433 = IL64(24);}}
                  X60QxX60Qh_431 = X60QxX60Qh_433;}}
              NI64 aX60Qh_434 = X60QxX60Qh_431;
              f_4 = ((NI64)(((NI64)fsLookupTable_0_sysvq0asl.a[((NU8)((NU32)(xX60Qh_429 >> aX60Qh_434)))]) + aX60Qh_434));
              returnLabelX60Qh_435: ;}}
          returnLabelX60Qh_428: ;}}
      if (IL64(0) < f_4){
        {
          (*fl_1) = f_4;
          NI64 s_94;
          {
            NU32 xX60Qh_436 = (*a_9).slBitmap_0.a[(*fl_1)];
            {
              {
                NU32 xX60Qh_439 = ((NU32)(xX60Qh_436 & ((NU32)(((NU32) ~ xX60Qh_436) + ((NU32)IL64(1))))));
                {
                  NI64 X60QxX60Qh_441;
                  if (xX60Qh_439 <= ((NU32)65535ull)){
                    {
                      NI64 X60QxX60Qh_442;
                      if (xX60Qh_439 <= ((NU32)IL64(255))){
                        {
                          X60QxX60Qh_442 = IL64(0);}}
                      else {
                        {
                          X60QxX60Qh_442 = IL64(8);}}
                      X60QxX60Qh_441 = X60QxX60Qh_442;}}
                  else {
                    {
                      NI64 X60QxX60Qh_443;
                      if (xX60Qh_439 <= ((NU32)16777215ull)){
                        {
                          X60QxX60Qh_443 = IL64(16);}}
                      else {
                        {
                          X60QxX60Qh_443 = IL64(24);}}
                      X60QxX60Qh_441 = X60QxX60Qh_443;}}
                  NI64 aX60Qh_444 = X60QxX60Qh_441;
                  s_94 = ((NI64)(((NI64)fsLookupTable_0_sysvq0asl.a[((NU8)((NU32)(xX60Qh_439 >> aX60Qh_444)))]) + aX60Qh_444));
                  returnLabelX60Qh_445: ;}}
              returnLabelX60Qh_438: ;}}
          (*sl_1) = s_94;
          result_56 = (*a_9).matrix_0.a[(*fl_1)].a[(*sl_1)];}}}}
  return result_56;}
void removeChunkFromMatrix_0_sysvq0asl(MemRegion_0_sysvq0asl* a_10, BigChunk_0_sysvq0asl* b_9){
  X60Qt_0_IAtupleArangetypeAiS64ZS0S23ZAR6AiS64ZS0S31_sysvq0asl X60Qtmptup_0 = mappingInsert_0_sysvq0asl((*b_9).Q.size_0);
  NI64 fl_4 = X60Qtmptup_0.fld_0;
  NI64 sl_6 = X60Qtmptup_0.fld_1;
  if ((!((*b_9).next_0 == NIM_NIL))){
    {
      (*(*b_9).next_0).prev_0 = (*b_9).prev_0;}}
  if ((!((*b_9).prev_0 == NIM_NIL))){
    {
      (*(*b_9).prev_0).next_0 = (*b_9).next_0;}}
  if ((*a_10).matrix_0.a[fl_4].a[sl_6] == b_9){
    {
      (*a_10).matrix_0.a[fl_4].a[sl_6] = (*b_9).next_0;
      if ((*a_10).matrix_0.a[fl_4].a[sl_6] == NIM_NIL){
        {
          clearBit_0_sysvq0asl(sl_6, (&(*a_10).slBitmap_0.a[fl_4]));
          if ((*a_10).slBitmap_0.a[fl_4] == ((NU32)0ull)){
            {
              clearBit_0_sysvq0asl(fl_4, (&(*a_10).flBitmap_0));}}}}}}
  (*b_9).prev_0 = NIM_NIL;
  (*b_9).next_0 = NIM_NIL;}
void removeChunkFromMatrix2_0_sysvq0asl(MemRegion_0_sysvq0asl* a_11, BigChunk_0_sysvq0asl* b_10, NI64 fl_3, NI64 sl_3){
  (*a_11).matrix_0.a[fl_3].a[sl_3] = (*b_10).next_0;
  if ((!((*a_11).matrix_0.a[fl_3].a[sl_3] == NIM_NIL))){
    {
      (*(*a_11).matrix_0.a[fl_3].a[sl_3]).prev_0 = NIM_NIL;}}
  else {
    {
      {
        NU32* destX60Qh_447 = (&(*a_11).slBitmap_0.a[fl_3]);
        {
          (*destX60Qh_447) = ((NU32)((*destX60Qh_447) & ((NU32) ~ ((NU32)(((NU32)1ull) << ((NI64)(sl_3 & IL64(31))))))));
          returnLabelX60Qh_448: ;}}
      if ((*a_11).slBitmap_0.a[fl_3] == ((NU32)0ull)){
        {
          {
            NU32* destX60Qh_450 = (&(*a_11).flBitmap_0);
            {
              (*destX60Qh_450) = ((NU32)((*destX60Qh_450) & ((NU32) ~ ((NU32)(((NU32)1ull) << ((NI64)(fl_3 & IL64(31))))))));
              returnLabelX60Qh_451: ;}}}}}}
  (*b_10).prev_0 = NIM_NIL;
  (*b_10).next_0 = NIM_NIL;}
void addChunkToMatrix_0_sysvq0asl(MemRegion_0_sysvq0asl* a_12, BigChunk_0_sysvq0asl* b_11){
  X60Qt_0_IAtupleArangetypeAiS64ZS0S23ZAR6AiS64ZS0S31_sysvq0asl X60Qtmptup_1 = mappingInsert_0_sysvq0asl((*b_11).Q.size_0);
  NI64 fl_5 = X60Qtmptup_1.fld_0;
  NI64 sl_7 = X60Qtmptup_1.fld_1;
  (*b_11).prev_0 = NIM_NIL;
  (*b_11).next_0 = (*a_12).matrix_0.a[fl_5].a[sl_7];
  if ((!((*a_12).matrix_0.a[fl_5].a[sl_7] == NIM_NIL))){
    {
      (*(*a_12).matrix_0.a[fl_5].a[sl_7]).prev_0 = b_11;}}
  (*a_12).matrix_0.a[fl_5].a[sl_7] = b_11;
  setBit_0_sysvq0asl(sl_7, (&(*a_12).slBitmap_0.a[fl_5]));
  setBit_0_sysvq0asl(fl_5, (&(*a_12).flBitmap_0));}
static inline void incCurrMem_0_sysvq0asl(MemRegion_0_sysvq0asl* a_13, NI64 bytes_0){
  NI64* X60Qdesugar_0 = (&(*a_13).currMem_0);
  (*X60Qdesugar_0) = ((NI64)((*X60Qdesugar_0) + bytes_0));}
void* allocPages_0_sysvq0asl(MemRegion_0_sysvq0asl* a_16, NI64 size_15){
  void* result_58;
  {
    {
      result_58 = mmap_0_sysvq0asl(NIM_NIL, ((size_t)size_15), ((int)((NI64)(((NI64)IL64(1)) | ((NI64)IL64(2))))), ((int)((NI64)(((NI64)(((NI64)IL64(32)) | ((NI64)IL64(2)))) | ((NI64)IL64(0))))), ((int)IL64(-1)), IL64(0));
      {
        if (result_58 == NIM_NIL){
          {
            goto X60QLX60Qh_462;}}
        {
          if ((!(result_58 == ((void*)IL64(-1))))){
            {
              goto X60QLX60Qh_463;}}}
        X60QLX60Qh_462: ;
        raiseOutOfMem_0_sysvq0asl();}
      X60QLX60Qh_463: ;
      returnLabelX60Qh_464: ;}}
  return result_58;}
void* tryAllocPages_0_sysvq0asl(MemRegion_0_sysvq0asl* a_17, NI64 size_16){
  void* result_59;
  {
    {
      result_59 = mmap_0_sysvq0asl(NIM_NIL, ((size_t)size_16), ((int)((NI64)(((NI64)IL64(1)) | ((NI64)IL64(2))))), ((int)((NI64)(((NI64)(((NI64)IL64(32)) | ((NI64)IL64(2)))) | ((NI64)IL64(0))))), ((int)IL64(-1)), IL64(0));
      if (result_59 == ((void*)IL64(-1))){
        {
          result_59 = NIM_NIL;}}
      returnLabelX60Qh_467: ;}}
  return result_59;}
void* llAlloc_0_sysvq0asl(MemRegion_0_sysvq0asl* a_18, NI64 size_17){
  void* result_60;
  if ((*a_18).llmem_0 == NIM_NIL){
    goto XC2QXB4Qct_1;}
  XC2QXB4Qcz_3: ;
  if ((!((*(*a_18).llmem_0).size_0 < size_17))){
    goto XC2QXB4Qce_2;}
  XC2QXB4Qct_1: ;
  {
    LLChunk_0_sysvq0asl* old_1 = (*a_18).llmem_0;
    void* X60Qx_26 = allocPages_0_sysvq0asl(a_18, ((NI64)IL64(4096)));
    (*a_18).llmem_0 = ((LLChunk_0_sysvq0asl*)X60Qx_26);
    incCurrMem_0_sysvq0asl(a_18, ((NI64)IL64(4096)));
    (*(*a_18).llmem_0).size_0 = ((NI64)(((NI64)IL64(4096)) - sizeof(LLChunk_0_sysvq0asl)));
    (*(*a_18).llmem_0).acc_0 = sizeof(LLChunk_0_sysvq0asl);
    (*(*a_18).llmem_0).next_0 = old_1;}
  XC2QXB4Qce_2: ;
  result_60 = ((void*)((NI64)(((NI64)(*a_18).llmem_0) + (*(*a_18).llmem_0).acc_0)));
  NI64* X60Qdesugar_2 = (&(*(*a_18).llmem_0).size_0);
  (*X60Qdesugar_2) = ((NI64)((*X60Qdesugar_2) - size_17));
  NI64* X60Qdesugar_3 = (&(*(*a_18).llmem_0).acc_0);
  (*X60Qdesugar_3) = ((NI64)((*X60Qdesugar_3) + size_17));
  zeroMem_0_sysvq0asl(result_60, size_17);
  return result_60;}
HeapLinks_0_sysvq0asl* addHeapLink_0_sysvq0asl(MemRegion_0_sysvq0asl* a_19, BigChunk_0_sysvq0asl* p_16, NI64 size_18){
  HeapLinks_0_sysvq0asl* result_61;
  HeapLinks_0_sysvq0asl* it_0 = (&(*a_19).heapLinks_0);
  while (NIM_TRUE){
    {
      if (it_0 == NIM_NIL){
        goto XC2QXB4Qcl_5;}
      XC2QXB4Qcz_6: ;
      if ((!(((NI64)(((NI64)(((NI64)((NI64)IL64(29))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) <= (*it_0).count_0))){
        goto XC2QXB4Qcl_5;}
      XC2QXB4Qct_3: ;
      {
        it_0 = (*it_0).next_0;}
      goto XC2QXB4Qce_4;
      XC2QXB4Qcl_5: ;
      {
        goto XC2QXB4Qlx_1;}
      XC2QXB4Qce_4: ;}}
  XC2QXB4Qlx_1: ;
  if (it_0 == NIM_NIL){
    {
      void* X60Qx_27 = llAlloc_0_sysvq0asl(a_19, sizeof(HeapLinks_0_sysvq0asl));
      HeapLinks_0_sysvq0asl* n_11 = ((HeapLinks_0_sysvq0asl*)X60Qx_27);
      (*n_11).next_0 = (*a_19).heapLinks_0.next_0;
      (*a_19).heapLinks_0.next_0 = n_11;
      (*n_11).chunks_0.a[IL64(0)] = (X60Qt_0_IAtupleAptrSX42igX43hunk0sysvq0aslZAiS64_sysvq0asl){
        .fld_0 = p_16, .fld_1 = size_18}
      ;
      (*n_11).count_0 = IL64(1);
      result_61 = n_11;}}
  else {
    {
      NI64 L_0 = (*it_0).count_0;
      (*it_0).chunks_0.a[L_0] = (X60Qt_0_IAtupleAptrSX42igX43hunk0sysvq0aslZAiS64_sysvq0asl){
        .fld_0 = p_16, .fld_1 = size_18}
      ;
      (*it_0).count_0 = ((NI64)(L_0 + IL64(1)));
      result_61 = it_0;}}
  return result_61;}
Trunk_0_sysvq0asl* intSetGet_0_sysvq0asl(IntSet_0_sysvq0asl* t_0, NI64 key_0){
  Trunk_0_sysvq0asl* result_62;
  Trunk_0_sysvq0asl* it_2 = (*t_0).data_0.a[((NI64)(key_0 & ((NI64)IL64(255))))];
  while (NIM_TRUE){
    {
      if ((!(it_2 == NIM_NIL))){
        {
          if ((*it_2).key_0 == key_0){
            {
              return it_2;}}
          it_2 = (*it_2).next_0;}}
      else {
        {
          goto XC2QXB4Qlx_1;}}}}
  XC2QXB4Qlx_1: ;
  result_62 = NIM_NIL;
  return result_62;}
NB8 contains_1_sysvq0asl(IntSet_0_sysvq0asl* s_5, NI64 key_2){
  NB8 result_64;
  Trunk_0_sysvq0asl* t_4 = intSetGet_0_sysvq0asl((&(*s_5)), ((NI64)(((NI64)key_2) >> ((NU64)((NI64)IL64(9))))));
  if ((!(t_4 == NIM_NIL))){
    {
      NI64 u_1 = ((NI64)(key_2 & ((NI64)IL64(511))));
      result_64 = (!(((NU64)((*t_4).bits_0.a[((NI64)(((NI64)u_1) >> ((NU64)((NI64)IL64(6)))))] & ((NU64)(((NU64)IL64(1)) << ((NI64)(u_1 & ((NI64)IL64(63)))))))) == ((NU64)IL64(0))));}}
  else {
    {
      result_64 = NIM_FALSE;}}
  return result_64;}
void incl_2_sysvq0asl(MemRegion_0_sysvq0asl* a_22, NI64 key_3){
  Trunk_0_sysvq0asl* t_5;
  {
    NI64 keyX60Qh_478 = ((NI64)(((NI64)key_3) >> ((NU64)((NI64)IL64(9)))));
    {
      {
        IntSet_0_sysvq0asl* tX60Qh_482 = (&(*a_22).chunkStarts_0);
        {
          Trunk_0_sysvq0asl* resultX60Qh_484;
          Trunk_0_sysvq0asl* itX60Qh_485 = (*tX60Qh_482).data_0.a[((NI64)(keyX60Qh_478 & ((NI64)IL64(255))))];
          while (NIM_TRUE){
            {
              if ((!(itX60Qh_485 == NIM_NIL))){
                {
                  if ((*itX60Qh_485).key_0 == keyX60Qh_478){
                    {
                      t_5 = itX60Qh_485;
                      goto returnLabelX60Qh_487;}}
                  itX60Qh_485 = (*itX60Qh_485).next_0;}}
              else {
                {
                  goto XC2QXB4QlxX60Qh_486;}}}}
          XC2QXB4QlxX60Qh_486: ;
          resultX60Qh_484 = NIM_NIL;
          t_5 = resultX60Qh_484;
          returnLabelX60Qh_487: ;}}
      if (t_5 == NIM_NIL){
        {
          void* X60QxX60Qh_480 = llAlloc_0_sysvq0asl(a_22, sizeof(Trunk_0_sysvq0asl));
          t_5 = ((Trunk_0_sysvq0asl*)X60QxX60Qh_480);
          (*t_5).next_0 = (*a_22).chunkStarts_0.data_0.a[((NI64)(keyX60Qh_478 & ((NI64)IL64(255))))];
          (*a_22).chunkStarts_0.data_0.a[((NI64)(keyX60Qh_478 & ((NI64)IL64(255))))] = t_5;
          (*t_5).key_0 = keyX60Qh_478;}}
      returnLabelX60Qh_481: ;}}
  NI64 u_2 = ((NI64)(key_3 & ((NI64)IL64(511))));
  (*t_5).bits_0.a[((NI64)(((NI64)u_2) >> ((NU64)((NI64)IL64(6)))))] = ((NU64)((*t_5).bits_0.a[((NI64)(((NI64)u_2) >> ((NU64)((NI64)IL64(6)))))] | ((NU64)(((NU64)IL64(1)) << ((NI64)(u_2 & ((NI64)IL64(63))))))));}
void excl_2_sysvq0asl(IntSet_0_sysvq0asl* s_6, NI64 key_4){
  Trunk_0_sysvq0asl* t_6 = intSetGet_0_sysvq0asl((&(*s_6)), ((NI64)(((NI64)key_4) >> ((NU64)((NI64)IL64(9))))));
  if ((!(t_6 == NIM_NIL))){
    {
      NI64 u_3 = ((NI64)(key_4 & ((NI64)IL64(511))));
      (*t_6).bits_0.a[((NI64)(((NI64)u_3) >> ((NU64)((NI64)IL64(6)))))] = ((NU64)((*t_6).bits_0.a[((NI64)(((NI64)u_3) >> ((NU64)((NI64)IL64(6)))))] & ((NU64) ~ ((NU64)(((NU64)IL64(1)) << ((NI64)(u_3 & ((NI64)IL64(63)))))))));}}}
static inline NB8 isSmallChunk_0_sysvq0asl(BaseChunk_0_sysvq0asl* c_0){
  NB8 result_66;
  result_66 = ((*c_0).size_0 <= ((NI64)(((NI64)IL64(4096)) - sizeof(SmallChunk_0_sysvq0asl))));
  return result_66;}
static inline NB8 chunkUnused_0_sysvq0asl(BaseChunk_0_sysvq0asl* c_1){
  NB8 result_67;
  result_67 = (((NI64)((*c_1).prevSize_0 & IL64(1))) == IL64(0));
  return result_67;}
static inline NI64 pageIndex_0_sysvq0asl(BaseChunk_0_sysvq0asl* c_2){
  NI64 result_68;
  result_68 = ((NI64)(((NI64)((NI64)c_2)) >> ((NU64)((NI64)IL64(12)))));
  return result_68;}
static inline BaseChunk_0_sysvq0asl* pageAddr_0_sysvq0asl(void* p_18){
  BaseChunk_0_sysvq0asl* result_70;
  result_70 = ((BaseChunk_0_sysvq0asl*)((NI64)(((NI64)p_18) & ((NI64) ~ ((NI64)IL64(4095))))));
  return result_70;}
BigChunk_0_sysvq0asl* requestOsChunks_0_sysvq0asl(MemRegion_0_sysvq0asl* a_25, NI64 size_19){
  BigChunk_0_sysvq0asl* result_71;
  if ((!(*a_25).blockChunkSizeIncrease_0)){
    {
      NI64 usedMem_0 = (*a_25).occ_0;
      if (usedMem_0 < ((NI64)(IL64(64) * IL64(1024)))){
        {
          (*a_25).nextChunkSize_0 = ((NI64)(((NI64)IL64(4096)) * IL64(4)));}}
      else {
        {
          NI64 X60Qx_32 = roundup_0_sysvq0asl(((NI64)(((NI64)usedMem_0) >> ((NU64)IL64(2)))), ((NI64)IL64(4096)));
          NI64 X60Qx_33 = min_3_sysvq0asl(X60Qx_32, ((NI64)((*a_25).nextChunkSize_0 * IL64(2))));
          (*a_25).nextChunkSize_0 = X60Qx_33;
          NI64 X60Qx_34 = min_3_sysvq0asl((*a_25).nextChunkSize_0, ((NI64)IL64(1056964608)));
          (*a_25).nextChunkSize_0 = ((NI64)X60Qx_34);}}}}
  NI64 size_40 = size_19;
  if ((*a_25).nextChunkSize_0 < size_40){
    {
      void* X60Qx_35 = allocPages_0_sysvq0asl(a_25, size_40);
      result_71 = ((BigChunk_0_sysvq0asl*)X60Qx_35);}}
  else {
    {
      void* X60Qx_36 = tryAllocPages_0_sysvq0asl(a_25, (*a_25).nextChunkSize_0);
      result_71 = ((BigChunk_0_sysvq0asl*)X60Qx_36);
      if (result_71 == NIM_NIL){
        {
          void* X60Qx_37 = allocPages_0_sysvq0asl(a_25, size_40);
          result_71 = ((BigChunk_0_sysvq0asl*)X60Qx_37);
          (*a_25).blockChunkSizeIncrease_0 = NIM_TRUE;}}
      else {
        {
          size_40 = (*a_25).nextChunkSize_0;}}}}
  incCurrMem_0_sysvq0asl(a_25, size_40);
  NI64* X60Qdesugar_4 = (&(*a_25).freeMem_0);
  (*X60Qdesugar_4) = ((NI64)((*X60Qdesugar_4) + size_40));
  HeapLinks_0_sysvq0asl* heapLink_0 = addHeapLink_0_sysvq0asl(a_25, result_71, size_40);
  (*result_71).next_0 = NIM_NIL;
  (*result_71).prev_0 = NIM_NIL;
  (*result_71).Q.size_0 = size_40;
  NI64 nxt_0 = ((NI64)((NU64)(((NU64)((NI64)result_71)) + ((NU64)size_40))));
  BaseChunk_0_sysvq0asl* next_2 = ((BaseChunk_0_sysvq0asl*)nxt_0);
  NI64 X60Qx_38 = pageIndex_0_sysvq0asl(next_2);
  NB8 X60Qx_39 = contains_1_sysvq0asl((&(*a_25).chunkStarts_0), X60Qx_38);
  if (X60Qx_39){
    {
      (*next_2).prevSize_0 = ((NI64)(size_40 | ((NI64)((*next_2).prevSize_0 & IL64(1)))));}}
  NI64 X60Qx_40;
  if ((!((*a_25).lastSize_0 == IL64(0)))){
    {
      X60Qx_40 = (*a_25).lastSize_0;}}
  else {
    {
      X60Qx_40 = ((NI64)IL64(4096));}}
  NI64 lastSize_0 = X60Qx_40;
  NI64 prv_0 = ((NI64)((NU64)(((NU64)((NI64)result_71)) - ((NU64)lastSize_0))));
  BaseChunk_0_sysvq0asl* prev_1 = ((BaseChunk_0_sysvq0asl*)prv_0);
  {
    NI64 X60Qx_43 = pageIndex_0_sysvq0asl(prev_1);
    NB8 X60Qx_44 = contains_1_sysvq0asl((&(*a_25).chunkStarts_0), X60Qx_43);
    if ((!X60Qx_44)){
      {
        goto X60QL_42;}}
    if ((!((*prev_1).size_0 == lastSize_0))){
      {
        goto X60QL_42;}}
    (*result_71).Q.prevSize_0 = ((NI64)(lastSize_0 | ((NI64)((*result_71).Q.prevSize_0 & IL64(1)))));}
  goto X60QL_41;
  X60QL_42: ;
  {
    (*result_71).Q.prevSize_0 = ((NI64)(IL64(0) | ((NI64)((*result_71).Q.prevSize_0 & IL64(1)))));}
  X60QL_41: ;
  (*a_25).lastSize_0 = size_40;
  return result_71;}
static inline NB8 isAccessible_0_sysvq0asl(MemRegion_0_sysvq0asl* a_26, void* p_19){
  NB8 result_72;
  NI64 X60Qx_45;
  {
    {
      X60Qx_45 = ((NI64)(((NI64)((NI64)p_19)) >> ((NU64)((NI64)IL64(12)))));
      returnLabelX60Qh_541: ;}}
  result_72 = contains_1_sysvq0asl((&(*a_26).chunkStarts_0), X60Qx_45);
  return result_72;}
static inline void updatePrevSize_0_sysvq0asl(MemRegion_0_sysvq0asl* a_27, BigChunk_0_sysvq0asl* c_5, NI64 prevSize_0){
  BaseChunk_0_sysvq0asl* ri_0 = ((BaseChunk_0_sysvq0asl*)((NI64)((NU64)(((NU64)((NI64)c_5)) + ((NU64)(*c_5).Q.size_0)))));
  NB8 X60Qx_46;
  {
    MemRegion_0_sysvq0asl* aX60Qh_542 = (&(*a_27));
    void* pX60Qh_543 = ((void*)ri_0);
    {
      NI64 X60QxX60Qh_545;
      {
        {
          X60QxX60Qh_545 = ((NI64)(((NI64)((NI64)pX60Qh_543)) >> ((NU64)((NI64)IL64(12)))));
          returnLabelX60Qh_549: ;}}
      X60Qx_46 = contains_1_sysvq0asl((&(*aX60Qh_542).chunkStarts_0), X60QxX60Qh_545);
      returnLabelX60Qh_546: ;}}
  if (X60Qx_46){
    {
      (*ri_0).prevSize_0 = ((NI64)(prevSize_0 | ((NI64)((*ri_0).prevSize_0 & IL64(1)))));}}}
BigChunk_0_sysvq0asl* splitChunk2_0_sysvq0asl(MemRegion_0_sysvq0asl* a_28, BigChunk_0_sysvq0asl* c_6, NI64 size_20){
  BigChunk_0_sysvq0asl* result_73;
  result_73 = ((BigChunk_0_sysvq0asl*)((NI64)((NU64)(((NU64)((NI64)c_6)) + ((NU64)size_20)))));
  (*result_73).Q.size_0 = ((NI64)((*c_6).Q.size_0 - size_20));
  (*result_73).next_0 = NIM_NIL;
  (*result_73).prev_0 = NIM_NIL;
  (*result_73).Q.prevSize_0 = size_20;
  (*result_73).Q.owner_0 = (*a_28).regionHandle_0;
  updatePrevSize_0_sysvq0asl(a_28, c_6, (*result_73).Q.size_0);
  (*c_6).Q.size_0 = size_20;
  NI64 X60Qx_47 = pageIndex_0_sysvq0asl(((BaseChunk_0_sysvq0asl*)result_73));
  incl_2_sysvq0asl(a_28, X60Qx_47);
  return result_73;}
void splitChunk_0_sysvq0asl(MemRegion_0_sysvq0asl* a_29, BigChunk_0_sysvq0asl* c_7, NI64 size_21){
  BigChunk_0_sysvq0asl* rest_0 = splitChunk2_0_sysvq0asl(a_29, c_7, size_21);
  addChunkToMatrix_0_sysvq0asl(a_29, rest_0);}
void freeBigChunk_0_sysvq0asl(MemRegion_0_sysvq0asl* a_30, BigChunk_0_sysvq0asl* c_8){
  BigChunk_0_sysvq0asl* c_30 = c_8;
  NI64* X60Qdesugar_5 = (&(*a_30).freeMem_0);
  (*X60Qdesugar_5) = ((NI64)((*X60Qdesugar_5) + (*c_30).Q.size_0));
  (*c_30).Q.prevSize_0 = ((NI64)((*c_30).Q.prevSize_0 & ((NI64) ~ IL64(1))));
  NI64 prevSize_1 = (*c_30).Q.prevSize_0;
  if ((!(prevSize_1 == IL64(0)))){
    {
      BaseChunk_0_sysvq0asl* le_0 = ((BaseChunk_0_sysvq0asl*)((NI64)((NU64)(((NU64)((NI64)c_30)) - ((NU64)prevSize_1)))));
      {
        NB8 X60Qx_49 = isAccessible_0_sysvq0asl((&(*a_30)), ((void*)le_0));
        if ((!X60Qx_49)){
          {
            goto X60QL_48;}}
        {
          NB8 X60Qx_50 = chunkUnused_0_sysvq0asl(le_0);
          if ((!X60Qx_50)){
            {
              goto X60QL_48;}}}
        {
          NB8 X60Qx_52 = isSmallChunk_0_sysvq0asl(le_0);
          if (X60Qx_52){
            {
              goto X60QL_51;}}
          if ((!((*le_0).size_0 < ((NI64)IL64(1056964608))))){
            {
              goto X60QL_51;}}
          removeChunkFromMatrix_0_sysvq0asl(a_30, ((BigChunk_0_sysvq0asl*)le_0));
          NI64* X60Qdesugar_6 = (&(*le_0).size_0);
          (*X60Qdesugar_6) = ((NI64)((*X60Qdesugar_6) + (*c_30).Q.size_0));
          NI64 X60Qx_53 = pageIndex_0_sysvq0asl(((BaseChunk_0_sysvq0asl*)c_30));
          excl_2_sysvq0asl((&(*a_30).chunkStarts_0), X60Qx_53);
          c_30 = ((BigChunk_0_sysvq0asl*)le_0);
          if (((NI64)IL64(1056964608)) < (*c_30).Q.size_0){
            {
              BigChunk_0_sysvq0asl* rest_1 = splitChunk2_0_sysvq0asl(a_30, c_30, ((NI64)IL64(1056964608)));
              addChunkToMatrix_0_sysvq0asl(a_30, c_30);
              c_30 = rest_1;}}}
        X60QL_51: ;}
      X60QL_48: ;}}
  BaseChunk_0_sysvq0asl* ri_1 = ((BaseChunk_0_sysvq0asl*)((NI64)((NU64)(((NU64)((NI64)c_30)) + ((NU64)(*c_30).Q.size_0)))));
  {
    NB8 X60Qx_55 = isAccessible_0_sysvq0asl((&(*a_30)), ((void*)ri_1));
    if ((!X60Qx_55)){
      {
        goto X60QL_54;}}
    {
      NB8 X60Qx_56 = chunkUnused_0_sysvq0asl(ri_1);
      if ((!X60Qx_56)){
        {
          goto X60QL_54;}}}
    {
      NB8 X60Qx_58 = isSmallChunk_0_sysvq0asl(ri_1);
      if (X60Qx_58){
        {
          goto X60QL_57;}}
      if ((!((*c_30).Q.size_0 < ((NI64)IL64(1056964608))))){
        {
          goto X60QL_57;}}
      removeChunkFromMatrix_0_sysvq0asl(a_30, ((BigChunk_0_sysvq0asl*)ri_1));
      NI64* X60Qdesugar_7 = (&(*c_30).Q.size_0);
      (*X60Qdesugar_7) = ((NI64)((*X60Qdesugar_7) + (*ri_1).size_0));
      NI64 X60Qx_59 = pageIndex_0_sysvq0asl(ri_1);
      excl_2_sysvq0asl((&(*a_30).chunkStarts_0), X60Qx_59);
      if (((NI64)IL64(1056964608)) < (*c_30).Q.size_0){
        {
          BigChunk_0_sysvq0asl* rest_2 = splitChunk2_0_sysvq0asl(a_30, c_30, ((NI64)IL64(1056964608)));
          addChunkToMatrix_0_sysvq0asl(a_30, rest_2);}}}
    X60QL_57: ;}
  X60QL_54: ;
  addChunkToMatrix_0_sysvq0asl(a_30, c_30);}
BigChunk_0_sysvq0asl* getBigChunk_0_sysvq0asl(MemRegion_0_sysvq0asl* a_31, NI64 size_22){
  BigChunk_0_sysvq0asl* result_74;
  NI64 size_41 = size_22;
  NI64 fl_6 = IL64(0);
  NI64 sl_8 = IL64(0);
  mappingSearch_0_sysvq0asl((&size_41), (&fl_6), (&sl_8));
  result_74 = findSuitableBlock_0_sysvq0asl((&(*a_31)), (&fl_6), (&sl_8));
  if (result_74 == NIM_NIL){
    {
      if (size_41 < ((NI64)(((NI64)IL64(128)) * ((NI64)IL64(4096))))){
        {
          result_74 = requestOsChunks_0_sysvq0asl(a_31, ((NI64)(((NI64)IL64(128)) * ((NI64)IL64(4096)))));
          splitChunk_0_sysvq0asl(a_31, result_74, size_41);}}
      else {
        {
          result_74 = requestOsChunks_0_sysvq0asl(a_31, size_41);
          if (size_41 < (*result_74).Q.size_0){
            {
              splitChunk_0_sysvq0asl(a_31, result_74, size_41);}}}}
      (*result_74).Q.owner_0 = (*a_31).regionHandle_0;}}
  else {
    {
      removeChunkFromMatrix2_0_sysvq0asl(a_31, result_74, fl_6, sl_8);
      if (((NI64)(size_41 + ((NI64)IL64(4096)))) <= (*result_74).Q.size_0){
        {
          splitChunk_0_sysvq0asl(a_31, result_74, size_41);}}}}
  (*result_74).Q.prevSize_0 = IL64(1);
  NI64 X60Qx_60 = pageIndex_0_sysvq0asl(((BaseChunk_0_sysvq0asl*)result_74));
  incl_2_sysvq0asl(a_31, X60Qx_60);
  NI64* X60Qdesugar_8 = (&(*a_31).freeMem_0);
  (*X60Qdesugar_8) = ((NI64)((*X60Qdesugar_8) - size_41));
  return result_74;}
BigChunk_0_sysvq0asl* getHugeChunk_0_sysvq0asl(MemRegion_0_sysvq0asl* a_32, NI64 size_23){
  BigChunk_0_sysvq0asl* result_75;
  void* X60Qx_61;
  {
    {
      {
        {
          X60Qx_61 = mmap_0_sysvq0asl(NIM_NIL, ((size_t)size_23), ((int)((NI64)(((NI64)IL64(1)) | ((NI64)IL64(2))))), ((int)((NI64)(((NI64)(((NI64)IL64(32)) | ((NI64)IL64(2)))) | ((NI64)IL64(0))))), ((int)IL64(-1)), IL64(0));
          {
            if (X60Qx_61 == NIM_NIL){
              {
                goto X60QLX60Qh_556;}}
            {
              if ((!(X60Qx_61 == ((void*)IL64(-1))))){
                {
                  goto X60QLX60Qh_557;}}}
            X60QLX60Qh_556: ;
            raiseOutOfMem_0_sysvq0asl();}
          X60QLX60Qh_557: ;
          returnLabelX60Qh_558: ;}}
      returnLabelX60Qh_553: ;}}
  result_75 = ((BigChunk_0_sysvq0asl*)X60Qx_61);
  {
    {
      NI64* X60QdesugarX60Qh_561 = (&(*a_32).currMem_0);
      (*X60QdesugarX60Qh_561) = ((NI64)((*X60QdesugarX60Qh_561) + size_23));
      returnLabelX60Qh_562: ;}}
  (*result_75).next_0 = NIM_NIL;
  (*result_75).prev_0 = NIM_NIL;
  (*result_75).Q.size_0 = size_23;
  (*result_75).Q.prevSize_0 = IL64(1);
  (*result_75).Q.owner_0 = (*a_32).regionHandle_0;
  NI64 X60Qx_62;
  {
    BaseChunk_0_sysvq0asl* cX60Qh_563 = ((BaseChunk_0_sysvq0asl*)result_75);
    {
      X60Qx_62 = ((NI64)(((NI64)((NI64)cX60Qh_563)) >> ((NU64)((NI64)IL64(12)))));
      returnLabelX60Qh_565: ;}}
  {
    {
      Trunk_0_sysvq0asl* tX60Qh_568;
      {
        NI64 keyX60Qh_572 = ((NI64)(((NI64)X60Qx_62) >> ((NU64)((NI64)IL64(9)))));
        {
          {
            IntSet_0_sysvq0asl* tX60Qh_576 = (&(*a_32).chunkStarts_0);
            {
              Trunk_0_sysvq0asl* resultX60Qh_578;
              Trunk_0_sysvq0asl* itX60Qh_579 = (*tX60Qh_576).data_0.a[((NI64)(keyX60Qh_572 & ((NI64)IL64(255))))];
              while (NIM_TRUE){
                {
                  if ((!(itX60Qh_579 == NIM_NIL))){
                    {
                      if ((*itX60Qh_579).key_0 == keyX60Qh_572){
                        {
                          tX60Qh_568 = itX60Qh_579;
                          goto returnLabelX60Qh_581;}}
                      itX60Qh_579 = (*itX60Qh_579).next_0;}}
                  else {
                    {
                      goto XC2QXB4QlxX60Qh_580;}}}}
              XC2QXB4QlxX60Qh_580: ;
              resultX60Qh_578 = NIM_NIL;
              tX60Qh_568 = resultX60Qh_578;
              returnLabelX60Qh_581: ;}}
          if (tX60Qh_568 == NIM_NIL){
            {
              void* X60QxX60Qh_574 = llAlloc_0_sysvq0asl(a_32, sizeof(Trunk_0_sysvq0asl));
              tX60Qh_568 = ((Trunk_0_sysvq0asl*)X60QxX60Qh_574);
              (*tX60Qh_568).next_0 = (*a_32).chunkStarts_0.data_0.a[((NI64)(keyX60Qh_572 & ((NI64)IL64(255))))];
              (*a_32).chunkStarts_0.data_0.a[((NI64)(keyX60Qh_572 & ((NI64)IL64(255))))] = tX60Qh_568;
              (*tX60Qh_568).key_0 = keyX60Qh_572;}}
          returnLabelX60Qh_575: ;}}
      NI64 uX60Qh_569 = ((NI64)(X60Qx_62 & ((NI64)IL64(511))));
      (*tX60Qh_568).bits_0.a[((NI64)(((NI64)uX60Qh_569) >> ((NU64)((NI64)IL64(6)))))] = ((NU64)((*tX60Qh_568).bits_0.a[((NI64)(((NI64)uX60Qh_569) >> ((NU64)((NI64)IL64(6)))))] | ((NU64)(((NU64)IL64(1)) << ((NI64)(uX60Qh_569 & ((NI64)IL64(63))))))));
      returnLabelX60Qh_570: ;}}
  return result_75;}
SmallChunk_0_sysvq0asl* getSmallChunk_0_sysvq0asl(MemRegion_0_sysvq0asl* a_34){
  SmallChunk_0_sysvq0asl* result_76;
  BigChunk_0_sysvq0asl* res_2 = getBigChunk_0_sysvq0asl(a_34, ((NI64)IL64(4096)));
  result_76 = ((SmallChunk_0_sysvq0asl*)res_2);
  return result_76;}
void deallocBigChunk_0_sysvq0asl(MemRegion_0_sysvq0asl* a_36, BigChunk_0_sysvq0asl* c_10){
  NI64* X60Qdesugar_9 = (&(*a_36).occ_0);
  (*X60Qdesugar_9) = ((NI64)((*X60Qdesugar_9) - (*c_10).Q.size_0));
  (*c_10).prev_0 = NIM_NIL;
  if (((NI64)IL64(1056964609)) <= (*c_10).Q.size_0){
    {
      {
        {
          NI64 sizeX60Qh_599 = (*c_10).Q.size_0;
          NI64 X60QxX60Qh_600;
          {
            BaseChunk_0_sysvq0asl* cX60Qh_602 = ((BaseChunk_0_sysvq0asl*)c_10);
            {
              X60QxX60Qh_600 = ((NI64)(((NI64)((NI64)cX60Qh_602)) >> ((NU64)((NI64)IL64(12)))));
              returnLabelX60Qh_604: ;}}
          excl_2_sysvq0asl((&(*a_36).chunkStarts_0), X60QxX60Qh_600);
          {
            {
              NI64 X60QxX60Qh_607;
              {
                NI64 xX60Qh_610 = (*a_36).maxMem_0;
                NI64 yX60Qh_611 = (*a_36).currMem_0;
                {
                  NI64 resultX60Qh_612;
                  if (yX60Qh_611 <= xX60Qh_610){
                    {
                      X60QxX60Qh_607 = xX60Qh_610;
                      goto returnLabelX60Qh_613;}}
                  resultX60Qh_612 = yX60Qh_611;
                  X60QxX60Qh_607 = resultX60Qh_612;
                  returnLabelX60Qh_613: ;}}
              (*a_36).maxMem_0 = X60QxX60Qh_607;
              NI64* X60QdesugarX60Qh_608 = (&(*a_36).currMem_0);
              (*X60QdesugarX60Qh_608) = ((NI64)((*X60QdesugarX60Qh_608) - sizeX60Qh_599));
              returnLabelX60Qh_609: ;}}
          {
            void* pX60Qh_614 = ((void*)c_10);
            {
              returnLabelX60Qh_616: ;}}
          returnLabelX60Qh_601: ;}}}}
  else {
    {
      freeBigChunk_0_sysvq0asl(a_36, c_10);}}}
static inline void addToSharedFreeListBigChunks_0_sysvq0asl(RegionHandle_0_sysvq0asl* handle_0, BigChunk_0_sysvq0asl* c_11){
  while (NIM_TRUE){
    {
      BigChunk_0_sysvq0asl* X60Qx_64 = __atomic_load_n((&(*handle_0).sharedFreeListBigChunks_0), __ATOMIC_RELAXED);
      __atomic_store_n((&(*c_11).next_0), X60Qx_64, __ATOMIC_RELAXED);
      NB8 X60Qx_65 = __atomic_compare_exchange_n((&(*handle_0).sharedFreeListBigChunks_0), (&(*c_11).next_0), c_11, NIM_TRUE, __ATOMIC_RELEASE, __ATOMIC_RELAXED);
      if (X60Qx_65){
        {
          goto XC2QXB4Qlx_1;}}}}
  XC2QXB4Qlx_1: ;}
static inline void addToSharedFreeList_0_sysvq0asl(RegionHandle_0_sysvq0asl* handle_1, FreeCell_0_sysvq0asl* f_1, NI64 size_24){
  while (NIM_TRUE){
    {
      FreeCell_0_sysvq0asl* X60Qx_68 = __atomic_load_n((&(*handle_1).sharedFreeLists_0.a[size_24]), __ATOMIC_RELAXED);
      __atomic_store_n((&(*f_1).next_0), X60Qx_68, __ATOMIC_RELAXED);
      NB8 X60Qx_69 = __atomic_compare_exchange_n((&(*handle_1).sharedFreeLists_0.a[size_24]), (&(*f_1).next_0), f_1, NIM_TRUE, __ATOMIC_RELEASE, __ATOMIC_RELAXED);
      if (X60Qx_69){
        {
          goto XC2QXB4Qlx_1;}}}}
  XC2QXB4Qlx_1: ;}
void compensateCounters_0_sysvq0asl(MemRegion_0_sysvq0asl* a_38, SmallChunk_0_sysvq0asl* c_12, NI64 size_25){
  FreeCell_0_sysvq0asl* it_3 = (*c_12).freeList_0;
  NI64 total_0 = IL64(0);
  while (NIM_TRUE){
    {
      if ((!(it_3 == NIM_NIL))){
        {
          total_0 = ((NI64)(total_0 + size_25));
          BaseChunk_0_sysvq0asl* X60Qx_70 = pageAddr_0_sysvq0asl(((void*)it_3));
          SmallChunk_0_sysvq0asl* chunk_0 = ((SmallChunk_0_sysvq0asl*)X60Qx_70);
          if ((!(c_12 == chunk_0))){
            {
              (*c_12).foreignCells_0 = ((NI32)((*c_12).foreignCells_0 + ((NI32)IL64(1))));}}
          it_3 = (*it_3).next_0;}}
      else {
        {
          goto XC2QXB4Qlx_1;}}}}
  XC2QXB4Qlx_1: ;
  (*c_12).free_0 = ((NI32)((*c_12).free_0 + ((NI32)total_0)));
  NI64* X60Qdesugar_10 = (&(*a_38).occ_0);
  (*X60Qdesugar_10) = ((NI64)((*X60Qdesugar_10) - total_0));}
void freeDeferredObjects_0_sysvq0asl(MemRegion_0_sysvq0asl* a_39){
  {
    NI64 X60Qlf_0 = IL64(0);
    NI64 X60Qlf_1 = ((NI64)IL64(20));
    NI64 X60Qii_0 = X60Qlf_0;
    while (NIM_TRUE){
      {
        if (X60Qii_0 <= X60Qlf_1){
          {
            {
              BigChunk_0_sysvq0asl* X60Qii_2;
              {
                {
                  if ((*a_39).sharedFreeListBigChunks_0 == NIM_NIL){
                    {
                      BigChunk_0_sysvq0asl** sharedHeadX60Qh_619 = (&(*(*a_39).regionHandle_0).sharedFreeListBigChunks_0);
                      BigChunk_0_sysvq0asl* X60QxX60Qh_620 = __atomic_load_n(sharedHeadX60Qh_619, __ATOMIC_RELAXED);
                      if ((!(X60QxX60Qh_620 == NIM_NIL))){
                        {
                          BigChunk_0_sysvq0asl* X60QxX60Qh_621 = __atomic_exchange_n(sharedHeadX60Qh_619, NIM_NIL, __ATOMIC_ACQUIRE);
                          (*a_39).sharedFreeListBigChunks_0 = X60QxX60Qh_621;}}}}
                  X60Qii_2 = (*a_39).sharedFreeListBigChunks_0;
                  if ((!(X60Qii_2 == NIM_NIL))){
                    {
                      (*a_39).sharedFreeListBigChunks_0 = (*X60Qii_2).next_0;
                      (*X60Qii_2).next_0 = NIM_NIL;}}
                  returnLabelX60Qh_622: ;}}
              if (X60Qii_2 == NIM_NIL){
                {
                  goto XC2QXB4Qlx_1;}}
              {
                {
                  NI64* X60QdesugarX60Qh_625 = (&(*a_39).occ_0);
                  (*X60QdesugarX60Qh_625) = ((NI64)((*X60QdesugarX60Qh_625) - (*X60Qii_2).Q.size_0));
                  (*X60Qii_2).prev_0 = NIM_NIL;
                  if (((NI64)IL64(1056964609)) <= (*X60Qii_2).Q.size_0){
                    {
                      {
                        {
                          NI64 sizeX60Qh_629 = (*X60Qii_2).Q.size_0;
                          NI64 X60QxX60Qh_630;
                          {
                            BaseChunk_0_sysvq0asl* cX60Qh_632 = ((BaseChunk_0_sysvq0asl*)X60Qii_2);
                            {
                              X60QxX60Qh_630 = ((NI64)(((NI64)((NI64)cX60Qh_632)) >> ((NU64)((NI64)IL64(12)))));
                              returnLabelX60Qh_634: ;}}
                          excl_2_sysvq0asl((&(*a_39).chunkStarts_0), X60QxX60Qh_630);
                          {
                            {
                              NI64 X60QxX60Qh_637;
                              {
                                NI64 xX60Qh_640 = (*a_39).maxMem_0;
                                NI64 yX60Qh_641 = (*a_39).currMem_0;
                                {
                                  NI64 resultX60Qh_642;
                                  if (yX60Qh_641 <= xX60Qh_640){
                                    {
                                      X60QxX60Qh_637 = xX60Qh_640;
                                      goto returnLabelX60Qh_643;}}
                                  resultX60Qh_642 = yX60Qh_641;
                                  X60QxX60Qh_637 = resultX60Qh_642;
                                  returnLabelX60Qh_643: ;}}
                              (*a_39).maxMem_0 = X60QxX60Qh_637;
                              NI64* X60QdesugarX60Qh_638 = (&(*a_39).currMem_0);
                              (*X60QdesugarX60Qh_638) = ((NI64)((*X60QdesugarX60Qh_638) - sizeX60Qh_629));
                              returnLabelX60Qh_639: ;}}
                          {
                            void* pX60Qh_644 = ((void*)X60Qii_2);
                            {
                              returnLabelX60Qh_646: ;}}
                          returnLabelX60Qh_631: ;}}}}
                  else {
                    {
                      freeBigChunk_0_sysvq0asl(a_39, X60Qii_2);}}
                  returnLabelX60Qh_626: ;}}}
            X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}}
        else {
          {
            goto X60Qii_1;}}}}
    X60Qii_1: ;}
  XC2QXB4Qlx_1: ;}
void* rawAlloc_0_sysvq0asl(MemRegion_0_sysvq0asl* a_41, NI64 requestedSize_0){
  void* result_80;
  NI64 size_44 = ((NI64)(((NI64)(requestedSize_0 + ((NI64)(((NI64)IL64(16)) - IL64(1))))) & ((NI64) ~ ((NI64)(((NI64)IL64(16)) - IL64(1))))));
  NI64 alignOff_1 = IL64(0);
  if (((NI64)(size_44 + alignOff_1)) <= ((NI64)(((NI64)IL64(4096)) - sizeof(SmallChunk_0_sysvq0asl)))){
    {
      NI64 s_96 = ((NI64)(((NI64)size_44) >> ((NU64)((NI64)IL64(4)))));
      SmallChunk_0_sysvq0asl* c_33 = (*a_41).freeSmallChunks_0.a[s_96];
      if (c_33 == NIM_NIL){
        goto XC2QXB4Qce_2;}
      XC2QXB4Qcz_3: ;
      if ((*c_33).chunkAlignOff_0 == ((NI32)alignOff_1)){
        goto XC2QXB4Qce_2;}
      XC2QXB4Qct_1: ;
      {
        c_33 = NIM_NIL;}
      XC2QXB4Qce_2: ;
      if (c_33 == NIM_NIL){
        {
          c_33 = getSmallChunk_0_sysvq0asl(a_41);
          (*c_33).freeList_0 = NIM_NIL;
          (*c_33).foreignCells_0 = ((NI32)IL64(0));
          (*c_33).chunkAlignOff_0 = ((NI32)alignOff_1);
          (*c_33).Q.size_0 = size_44;
          (*c_33).acc_0 = ((NU32)((NI64)(alignOff_1 + size_44)));
          (*c_33).free_0 = ((NI32)((NI64)(((NI64)(((NI64)(((NI64)IL64(4096)) - sizeof(SmallChunk_0_sysvq0asl))) - alignOff_1)) - size_44)));
          (*c_33).next_0 = NIM_NIL;
          (*c_33).prev_0 = NIM_NIL;
          if ((*c_33).freeList_0 == NIM_NIL){
            {
              FreeCell_0_sysvq0asl** sharedHead_2 = (&(*(*c_33).Q.owner_0).sharedFreeLists_0.a[s_96]);
              FreeCell_0_sysvq0asl* X60Qx_73 = __atomic_load_n(sharedHead_2, __ATOMIC_RELAXED);
              if ((!(X60Qx_73 == NIM_NIL))){
                {
                  FreeCell_0_sysvq0asl* X60Qx_74 = __atomic_exchange_n(sharedHead_2, NIM_NIL, __ATOMIC_ACQUIRE);
                  (*c_33).freeList_0 = X60Qx_74;}}
              if ((!((*c_33).freeList_0 == NIM_NIL))){
                {
                  compensateCounters_0_sysvq0asl(a_41, c_33, size_44);}}}}
          if (size_44 <= ((NI64)(*c_33).free_0)){
            {
              listAdd_0_Ik4wxhz_sysvq0asl((&(*a_41).freeSmallChunks_0.a[s_96]), c_33);}}
          result_80 = ((void*)((NI64)(((NI64)((void*)((void*)(&(*c_33).data_0)))) + alignOff_1)));}}
      else {
        {
          if ((*c_33).freeList_0 == NIM_NIL){
            {
              result_80 = ((void*)((NI64)((NU64)(((NU64)((NI64)(&(*c_33).data_0))) + ((NU64)((NI64)(*c_33).acc_0))))));
              (*c_33).acc_0 = ((NU32)((*c_33).acc_0 + ((NU32)size_44)));}}
          else {
            {
              result_80 = ((void*)(*c_33).freeList_0);
              (*c_33).freeList_0 = (*(*c_33).freeList_0).next_0;
              BaseChunk_0_sysvq0asl* X60Qx_75 = pageAddr_0_sysvq0asl(result_80);
              if ((!(((SmallChunk_0_sysvq0asl*)X60Qx_75) == c_33))){
                {
                  (*c_33).foreignCells_0 = ((NI32)((*c_33).foreignCells_0 - ((NI32)IL64(1))));}}
              else {
                {
                  }}}}
          (*c_33).free_0 = ((NI32)((*c_33).free_0 - ((NI32)size_44)));
          if ((*c_33).freeList_0 == NIM_NIL){
            {
              FreeCell_0_sysvq0asl** sharedHead_3 = (&(*(*c_33).Q.owner_0).sharedFreeLists_0.a[s_96]);
              FreeCell_0_sysvq0asl* X60Qx_76 = __atomic_load_n(sharedHead_3, __ATOMIC_RELAXED);
              if ((!(X60Qx_76 == NIM_NIL))){
                {
                  FreeCell_0_sysvq0asl* X60Qx_77 = __atomic_exchange_n(sharedHead_3, NIM_NIL, __ATOMIC_ACQUIRE);
                  (*c_33).freeList_0 = X60Qx_77;}}
              if ((!((*c_33).freeList_0 == NIM_NIL))){
                {
                  compensateCounters_0_sysvq0asl(a_41, c_33, size_44);}}}}
          if (((NI64)(*c_33).free_0) < size_44){
            {
              listRemove_0_Ibzev091_sysvq0asl((&(*a_41).freeSmallChunks_0.a[s_96]), c_33);}}}}
      NI64* X60Qdesugar_11 = (&(*a_41).occ_0);
      (*X60Qdesugar_11) = ((NI64)((*X60Qdesugar_11) + size_44));}}
  else {
    {
      freeDeferredObjects_0_sysvq0asl(a_41);
      NI64 alignPad_1 = IL64(0);
      size_44 = ((NI64)(((NI64)(requestedSize_0 + sizeof(BigChunk_0_sysvq0asl))) + alignPad_1));
      BigChunk_0_sysvq0asl* X60Qx_78;
      if (((NI64)IL64(1056964609)) <= size_44){
        {
          BigChunk_0_sysvq0asl* X60Qx_79 = getHugeChunk_0_sysvq0asl(a_41, size_44);
          X60Qx_78 = X60Qx_79;}}
      else {
        {
          BigChunk_0_sysvq0asl* X60Qx_80 = getBigChunk_0_sysvq0asl(a_41, size_44);
          X60Qx_78 = X60Qx_80;}}
      BigChunk_0_sysvq0asl* c_34 = X60Qx_78;
      result_80 = ((void*)((NI64)(((NI64)((void*)((void*)(&(*c_34).data_0)))) + alignPad_1)));
      (*c_34).prev_0 = ((BigChunk_0_sysvq0asl*)result_80);
      NI64* X60Qdesugar_12 = (&(*a_41).occ_0);
      (*X60Qdesugar_12) = ((NI64)((*X60Qdesugar_12) + (*c_34).Q.size_0));}}
  return result_80;}
void rawDealloc_0_sysvq0asl(MemRegion_0_sysvq0asl* a_44, void* p_20){
  BaseChunk_0_sysvq0asl* c_39 = pageAddr_0_sysvq0asl(p_20);
  NB8 X60Qx_90 = isSmallChunk_0_sysvq0asl(c_39);
  if (X60Qx_90){
    {
      SmallChunk_0_sysvq0asl* c_40 = ((SmallChunk_0_sysvq0asl*)c_39);
      NI64 s_98 = (*c_40).Q.size_0;
      FreeCell_0_sysvq0asl* f_5 = ((FreeCell_0_sysvq0asl*)p_20);
      RegionHandle_0_sysvq0asl* owner_0 = (*c_40).Q.owner_0;
      if (owner_0 == (*a_44).regionHandle_0){
        {
          NI64* X60Qdesugar_15 = (&(*a_44).occ_0);
          (*X60Qdesugar_15) = ((NI64)((*X60Qdesugar_15) - s_98));
          SmallChunk_0_sysvq0asl* activeChunk_0 = (*a_44).freeSmallChunks_0.a[((NI64)(((NI64)s_98) >> ((NU64)((NI64)IL64(4)))))];
          if (activeChunk_0 == NIM_NIL){
            goto XC2QXB4Qcl_3;}
          XC2QXB4Qcz_5: ;
          if (c_40 == activeChunk_0){
            goto XC2QXB4Qcl_3;}
          XC2QXB4Qcz_4: ;
          if ((!((*activeChunk_0).chunkAlignOff_0 == (*c_40).chunkAlignOff_0))){
            goto XC2QXB4Qcl_3;}
          XC2QXB4Qct_1: ;
          {
            (*f_5).next_0 = (*activeChunk_0).freeList_0;
            (*activeChunk_0).freeList_0 = f_5;
            (*activeChunk_0).free_0 = ((NI32)((*activeChunk_0).free_0 + ((NI32)s_98)));
            (*activeChunk_0).foreignCells_0 = ((NI32)((*activeChunk_0).foreignCells_0 + ((NI32)IL64(1))));}
          goto XC2QXB4Qce_2;
          XC2QXB4Qcl_3: ;
          {
            (*f_5).next_0 = (*c_40).freeList_0;
            (*c_40).freeList_0 = f_5;
            if (((NI64)(*c_40).free_0) < s_98){
              {
                listAdd_0_Ik4wxhz_sysvq0asl((&(*a_44).freeSmallChunks_0.a[((NI64)(((NI64)s_98) >> ((NU64)((NI64)IL64(4)))))]), c_40);
                (*c_40).free_0 = ((NI32)((*c_40).free_0 + ((NI32)s_98)));}}
            else {
              {
                (*c_40).free_0 = ((NI32)((*c_40).free_0 + ((NI32)s_98)));}}}
          XC2QXB4Qce_2: ;}}
      else {
        {
          addToSharedFreeList_0_sysvq0asl(owner_0, f_5, ((NI64)(((NI64)s_98) >> ((NU64)((NI64)IL64(4))))));}}}}
  else {
    {
      RegionHandle_0_sysvq0asl* owner_1 = (*c_39).owner_0;
      if (owner_1 == (*a_44).regionHandle_0){
        {
          deallocBigChunk_0_sysvq0asl(a_44, ((BigChunk_0_sysvq0asl*)c_39));}}
      else {
        {
          addToSharedFreeListBigChunks_0_sysvq0asl(owner_1, ((BigChunk_0_sysvq0asl*)c_39));}}}}}
void* alloc_1_sysvq0asl(NI64 size_29){
  void* result_91;
  {
    {
      result_91 = rawAlloc_0_sysvq0asl((&allocator_0_sysvq0asl), size_29);
      returnLabelX60Qh_889: ;}}
  return result_91;}
void* realloc_1_sysvq0asl(void* p_25, NI64 size_31){
  void* result_93;
  {
    {
      result_93 = NIM_NIL;
      if (IL64(0) < size_31){
        {
          {
            {
              result_93 = rawAlloc_0_sysvq0asl((&allocator_0_sysvq0asl), size_31);
              returnLabelX60Qh_914: ;}}
          if (result_93 == NIM_NIL){
            goto XC2QXB4QceX60Qh_909;}
          XC2QXB4QczX60Qh_905: ;
          if (p_25 == NIM_NIL){
            goto XC2QXB4QceX60Qh_909;}
          XC2QXB4QctX60Qh_906: ;
          {
            NI64 X60QxX60Qh_907;
            {
              {
                BaseChunk_0_sysvq0asl* cX60Qh_917;
                {
                  {
                    cX60Qh_917 = ((BaseChunk_0_sysvq0asl*)((NI64)(((NI64)p_25) & ((NI64) ~ ((NI64)IL64(4095))))));
                    returnLabelX60Qh_922: ;}}
                X60QxX60Qh_907 = (*cX60Qh_917).size_0;
                if ((!((*cX60Qh_917).size_0 <= ((NI64)(((NI64)IL64(4096)) - sizeof(SmallChunk_0_sysvq0asl)))))){
                  {
                    X60QxX60Qh_907 = ((NI64)(X60QxX60Qh_907 - sizeof(BigChunk_0_sysvq0asl)));}}
                returnLabelX60Qh_919: ;}}
            NI64 X60QxX60Qh_908;
            {
              {
                NI64 resultX60Qh_926;
                if (X60QxX60Qh_907 <= size_31){
                  {
                    X60QxX60Qh_908 = X60QxX60Qh_907;
                    goto returnLabelX60Qh_927;}}
                resultX60Qh_926 = size_31;
                X60QxX60Qh_908 = resultX60Qh_926;
                returnLabelX60Qh_927: ;}}
            {
              {
                memcpy(result_93, p_25, ((size_t)X60QxX60Qh_908));
                returnLabelX60Qh_931: ;}}
            {
              {
                rawDealloc_0_sysvq0asl((&allocator_0_sysvq0asl), p_25);
                returnLabelX60Qh_934: ;}}}
          XC2QXB4QceX60Qh_909: ;}}
      else {
        {
          if ((!(p_25 == NIM_NIL))){
            {
              {
                {
                  rawDealloc_0_sysvq0asl((&allocator_0_sysvq0asl), p_25);
                  returnLabelX60Qh_937: ;}}}}}}
      returnLabelX60Qh_910: ;}}
  return result_93;}
void dealloc_1_sysvq0asl(void* p_26){
  {
    {
      rawDealloc_0_sysvq0asl((&allocator_0_sysvq0asl), p_26);
      returnLabelX60Qh_940: ;}}}
NI64 allocatedSize_0_sysvq0asl(void* p_27){
  NI64 result_94;
  {
    {
      BaseChunk_0_sysvq0asl* cX60Qh_943;
      {
        {
          cX60Qh_943 = ((BaseChunk_0_sysvq0asl*)((NI64)(((NI64)p_27) & ((NI64) ~ ((NI64)IL64(4095))))));
          returnLabelX60Qh_948: ;}}
      result_94 = (*cX60Qh_943).size_0;
      if ((!((*cX60Qh_943).size_0 <= ((NI64)(((NI64)IL64(4096)) - sizeof(SmallChunk_0_sysvq0asl)))))){
        {
          result_94 = ((NI64)(result_94 - sizeof(BigChunk_0_sysvq0asl)));}}
      returnLabelX60Qh_945: ;}}
  return result_94;}
void* allocFixed_0_sysvq0asl(NI64 size_32){
  void* result_98;
  {
    {
      {
        {
          result_98 = rawAlloc_0_sysvq0asl((&allocator_0_sysvq0asl), size_32);
          returnLabelX60Qh_965: ;}}
      returnLabelX60Qh_961: ;}}
  return result_98;}
N_NIMCALL(void, continueAfterOutOfMem_0_sysvq0asl)(NI64 size_33){
  if (missingBytes_0_sysvq0asl < ((NI64)(((NI64)IL64(9223372036854775807)) - size_33))){
    {
      missingBytes_0_sysvq0asl = ((NI64)(missingBytes_0_sysvq0asl + size_33));}}
  else {
    {
      missingBytes_0_sysvq0asl = ((NI64)IL64(9223372036854775807));}}}
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_109;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_saddll_overflow(oldCap_0, addedElements_0, (long long int*)(&X60QconstRefTemp_0));
  NI64 requiredLen_0 = X60QconstRefTemp_0;
  if (LENGC_OVF_){
    {
      result_109 = ((NI64)IL64(9223372036854775807));}}
  else {
    {
      NI64 X60QconstRefTemp_1;
      LENGC_OVF_ = __builtin_saddll_overflow(oldCap_0, ((NI64)(((NI64)oldCap_0) >> ((NU64)IL64(1)))), (long long int*)(&X60QconstRefTemp_1));
      result_109 = X60QconstRefTemp_1;
      if (LENGC_OVF_){
        {
          result_109 = requiredLen_0;}}
      else {
        {
          {
            {
              NI64 resultX60Qh_973;
              if (requiredLen_0 <= result_109){
                {
                  result_109 = result_109;
                  goto returnLabelX60Qh_974;}}
              resultX60Qh_973 = requiredLen_0;
              result_109 = resultX60Qh_973;
              returnLabelX60Qh_974: ;}}}}
      if ((!(((NI64)IL64(4611686018427387903)) < result_109))){
        goto XC2QXB4Qce_2;}
      XC2QXB4Qcz_3: ;
      if ((!(requiredLen_0 <= ((NI64)IL64(4611686018427387903))))){
        goto XC2QXB4Qce_2;}
      XC2QXB4Qct_1: ;
      {
        result_109 = ((NI64)IL64(4611686018427387903));}
      XC2QXB4Qce_2: ;}}
  return result_109;}
static inline NI64 ssLenOf_0_sysvq0asl(NU64 bytes_2){
  NI64 result_121;
  result_121 = ((NI64)((NU64)(bytes_2 & 255ull)));
  return result_121;}
NI64 len_4_sysvq0asl(string_0_sysvq0asl s_39){
  NI64 result_124;
  {
    NU64 bytesX60Qh_978 = s_39.bytes_0;
    {
      result_124 = ((NI64)((NU64)(bytesX60Qh_978 & 255ull)));
      returnLabelX60Qh_980: ;}}
  if (((NI64)IL64(14)) < result_124){
    {
      result_124 = (*s_39.more_0).fullLen_0;}}
  return result_124;}
NC8* readRawData_0_sysvq0asl(string_0_sysvq0asl* s_45, NI64 start_0){
  NC8* result_131;
  NI64 X60Qx_97;
  {
    NU64 bytesX60Qh_993 = (*s_45).bytes_0;
    {
      X60Qx_97 = ((NI64)((NU64)(bytesX60Qh_993 & 255ull)));
      returnLabelX60Qh_995: ;}}
  if (((NI64)IL64(14)) < X60Qx_97){
    {
      result_131 = ((NC8*)((NU64)(((NU64)(&(*(*s_45).more_0).data_0[IL64(0)])) + ((NU64)start_0))));}}
  else {
    {
      result_131 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*s_45).bytes_0)) + 1ull)))) + ((NU64)start_0))));}}
  return result_131;}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
N_NOINLINE void destroyHeapStr_0_sysvq0asl(LongString_0_sysvq0asl* more_1){
  NB8 X60Qx_98 = arcDec_0_sysvq0asl((&(*more_1).rc_0));
  if (X60Qx_98){
    {
      dealloc_1_sysvq0asl(((void*)more_1));}}}
void nimStrDestroy(string_0_sysvq0asl s_49){
  NI64 X60Qx_99;
  {
    NU64 bytesX60Qh_996 = s_49.bytes_0;
    {
      X60Qx_99 = ((NI64)((NU64)(bytesX60Qh_996 & 255ull)));
      returnLabelX60Qh_998: ;}}
  if (X60Qx_99 == ((NI64)IL64(255))){
    {
      destroyHeapStr_0_sysvq0asl(s_49.more_0);}}}
void nimStrCopy(string_0_sysvq0asl* dest_13, string_0_sysvq0asl src_7){
  NI64 ssrc_0;
  {
    NU64 bytesX60Qh_999 = src_7.bytes_0;
    {
      ssrc_0 = ((NI64)((NU64)(bytesX60Qh_999 & 255ull)));
      returnLabelX60Qh_1001: ;}}
  if (ssrc_0 <= ((NI64)IL64(14))){
    {
      NI64 sdest_0;
      {
        NU64 bytesX60Qh_1002 = (*dest_13).bytes_0;
        {
          sdest_0 = ((NI64)((NU64)(bytesX60Qh_1002 & 255ull)));
          returnLabelX60Qh_1004: ;}}
      if (sdest_0 == ((NI64)IL64(255))){
        {
          NB8 X60Qx_100;
          {
            NI64* memLocX60Qh_1005 = (&(*(*dest_13).more_0).rc_0);
            {
              NI64 X60QxX60Qh_1007 = __atomic_load_n((&(*memLocX60Qh_1005)), __ATOMIC_ACQUIRE);
              if (X60QxX60Qh_1007 == IL64(0)){
                {
                  X60Qx_100 = NIM_TRUE;}}
              else {
                {
                  NI64 X60QxX60Qh_1008 = __atomic_sub_fetch((&(*memLocX60Qh_1005)), IL64(1), __ATOMIC_SEQ_CST);
                  X60Qx_100 = (X60QxX60Qh_1008 < IL64(0));}}
              returnLabelX60Qh_1009: ;}}
          if (X60Qx_100){
            {
              {
                void* pX60Qh_1010 = ((void*)(*dest_13).more_0);
                {
                  {
                    {
                      rawDealloc_0_sysvq0asl((&allocator_0_sysvq0asl), pX60Qh_1010);
                      returnLabelX60Qh_1014: ;}}
                  returnLabelX60Qh_1011: ;}}}}}}
      {
        void* destX60Qh_1015 = ((void*)(&(*dest_13).bytes_0));
        void* srcX60Qh_1016 = ((void*)(&src_7.bytes_0));
        NI64 sizeX60Qh_1017 = sizeof(string_0_sysvq0asl);
        {
          memcpy(destX60Qh_1015, srcX60Qh_1016, ((size_t)sizeX60Qh_1017));
          returnLabelX60Qh_1018: ;}}}}
  else {
    {
      if ((&(*dest_13)) == (&src_7)){
        {
          return;}}
      NI64 sdest_1;
      {
        NU64 bytesX60Qh_1019 = (*dest_13).bytes_0;
        {
          sdest_1 = ((NI64)((NU64)(bytesX60Qh_1019 & 255ull)));
          returnLabelX60Qh_1021: ;}}
      if (sdest_1 == ((NI64)IL64(255))){
        {
          NB8 X60Qx_101;
          {
            NI64* memLocX60Qh_1022 = (&(*(*dest_13).more_0).rc_0);
            {
              NI64 X60QxX60Qh_1024 = __atomic_load_n((&(*memLocX60Qh_1022)), __ATOMIC_ACQUIRE);
              if (X60QxX60Qh_1024 == IL64(0)){
                {
                  X60Qx_101 = NIM_TRUE;}}
              else {
                {
                  NI64 X60QxX60Qh_1025 = __atomic_sub_fetch((&(*memLocX60Qh_1022)), IL64(1), __ATOMIC_SEQ_CST);
                  X60Qx_101 = (X60QxX60Qh_1025 < IL64(0));}}
              returnLabelX60Qh_1026: ;}}
          if (X60Qx_101){
            {
              {
                void* pX60Qh_1027 = ((void*)(*dest_13).more_0);
                {
                  {
                    {
                      rawDealloc_0_sysvq0asl((&allocator_0_sysvq0asl), pX60Qh_1027);
                      returnLabelX60Qh_1031: ;}}
                  returnLabelX60Qh_1028: ;}}}}}}
      if (ssrc_0 == ((NI64)IL64(255))){
        {
          {
            NI64* memLocX60Qh_1032 = (&(*src_7.more_0).rc_0);
            {
              NI64 X60QxX60Qh_1033 = __atomic_add_fetch((&(*memLocX60Qh_1032)), IL64(1), __ATOMIC_SEQ_CST);
              returnLabelX60Qh_1034: ;}}}}
      {
        void* destX60Qh_1035 = ((void*)(&(*dest_13).bytes_0));
        void* srcX60Qh_1036 = ((void*)(&src_7.bytes_0));
        NI64 sizeX60Qh_1037 = sizeof(string_0_sysvq0asl);
        {
          memcpy(destX60Qh_1035, srcX60Qh_1036, ((size_t)sizeX60Qh_1037));
          returnLabelX60Qh_1038: ;}}}}}
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_50){
  string_0_sysvq0asl result_132;
  NI64 X60Qx_102;
  {
    NU64 bytesX60Qh_1039 = s_50.bytes_0;
    {
      X60Qx_102 = ((NI64)((NU64)(bytesX60Qh_1039 & 255ull)));
      returnLabelX60Qh_1041: ;}}
  if (X60Qx_102 == ((NI64)IL64(255))){
    {
      {
        NI64* memLocX60Qh_1042 = (&(*s_50.more_0).rc_0);
        {
          NI64 X60QxX60Qh_1043 = __atomic_add_fetch((&(*memLocX60Qh_1042)), IL64(1), __ATOMIC_SEQ_CST);
          returnLabelX60Qh_1044: ;}}}}
  result_132 = (string_0_sysvq0asl){
    .bytes_0 = s_50.bytes_0, .more_0 = s_50.more_0}
  ;
  return result_132;}
static inline LongString_0_sysvq0asl* allocLong_0_sysvq0asl(NI64 cap_1){
  LongString_0_sysvq0asl* result_136;
  if (((NI64)IL64(4611686018427387903)) < cap_1){
    {
      result_136 = NIM_NIL;}}
  else {
    {
      void* X60Qx_104;
      {
        NI64 sizeX60Qh_1050 = ((NI64)(((NI64)IL64(24)) + cap_1));
        {
          {
            {
              X60Qx_104 = rawAlloc_0_sysvq0asl((&allocator_0_sysvq0asl), sizeX60Qh_1050);
              returnLabelX60Qh_1056: ;}}
          returnLabelX60Qh_1052: ;}}
      result_136 = ((LongString_0_sysvq0asl*)X60Qx_104);}}
  return result_136;}
static inline NI64 growCap_0_sysvq0asl(NI64 newLen_6, NI64 grown_0){
  NI64 result_137;
  result_137 = grown_0;
  if ((!(((NI64)IL64(4611686018427387903)) < result_137))){
    goto XC2QXB4Qce_2;}
  XC2QXB4Qcz_3: ;
  if ((!(newLen_6 <= ((NI64)IL64(4611686018427387903))))){
    goto XC2QXB4Qce_2;}
  XC2QXB4Qct_1: ;
  {
    result_137 = ((NI64)IL64(4611686018427387903));}
  XC2QXB4Qce_2: ;
  return result_137;}
static inline void initLongString_0_sysvq0asl(LongString_0_sysvq0asl* p_29, NI64 len_4, NI64 cap_2){
  (*p_29).rc_0 = IL64(0);
  (*p_29).fullLen_0 = len_4;
  (*p_29).capImpl_0 = cap_2;}
static inline NI64 ssResize_0_sysvq0asl(NI64 old_0){
  NI64 result_138;
  NI64 X60Qx_105;
  if (old_0 <= IL64(0)){
    {
      X60Qx_105 = IL64(4);}}
  else {
    {
      if (old_0 <= IL64(32767)){
        {
          X60Qx_105 = ((NI64)(old_0 * IL64(2)));}}
      else {
        {
          X60Qx_105 = ((NI64)(((NI64)(old_0 / IL64(2))) + old_0));}}}}
  result_138 = X60Qx_105;
  return result_138;}
void ensureUniqueLong_0_sysvq0asl(string_0_sysvq0asl* s_51, NI64 oldLen_0, NI64 newLen_7){
  NI64 sl_11 = ssLenOf_0_sysvq0asl((*s_51).bytes_0);
  NB8 isHeap_0 = (sl_11 == ((NI64)IL64(255)));
  NI64 X60Qx_106;
  if (isHeap_0){
    {
      X60Qx_106 = (*(*s_51).more_0).capImpl_0;}}
  else {
    {
      X60Qx_106 = IL64(0);}}
  NI64 cap_3 = X60Qx_106;
  {
    if ((!isHeap_0)){
      {
        goto X60QL_108;}}
    {
      NB8 X60Qx_109 = arcIsUnique_0_sysvq0asl((&(*(*s_51).more_0).rc_0));
      if ((!X60Qx_109)){
        {
          goto X60QL_108;}}}
    if ((!(newLen_7 <= cap_3))){
      {
        goto X60QL_108;}}
    (*(*s_51).more_0).fullLen_0 = newLen_7;
    if (oldLen_0 < ((NI64)IL64(7))){
      {
        copyMem_0_sysvq0asl(((void*)((NC8*)((NU64)(((NU64)(&(*s_51).bytes_0)) + 1ull)))), ((void*)(&(*(*s_51).more_0).data_0[IL64(0)])), oldLen_0);}}}
  goto X60QL_107;
  X60QL_108: ;
  {
    NI64 X60Qx_110;
    if (cap_3 < newLen_7){
      {
        NI64 X60Qx_111 = ssResize_0_sysvq0asl(cap_3);
        NI64 X60Qx_112 = max_3_sysvq0asl(newLen_7, X60Qx_111);
        NI64 X60Qx_113 = growCap_0_sysvq0asl(newLen_7, X60Qx_112);
        X60Qx_110 = X60Qx_113;}}
    else {
      {
        X60Qx_110 = cap_3;}}
    NI64 newCap_2 = X60Qx_110;
    LongString_0_sysvq0asl* p_50 = allocLong_0_sysvq0asl(newCap_2);
    if ((!(p_50 == NIM_NIL))){
      {
        initLongString_0_sysvq0asl(p_50, newLen_7, newCap_2);
        if (isHeap_0){
          {
            LongString_0_sysvq0asl* old_2 = (*s_51).more_0;
            NI64 X60Qx_114 = min_3_sysvq0asl(oldLen_0, newCap_2);
            copyMem_0_sysvq0asl(((void*)(&(*p_50).data_0[IL64(0)])), ((void*)(&(*old_2).data_0[IL64(0)])), X60Qx_114);
            NB8 X60Qx_115 = arcDec_0_sysvq0asl((&(*old_2).rc_0));
            if (X60Qx_115){
              {
                dealloc_1_sysvq0asl(((void*)old_2));}}}}
        else {
          {
            NI64 X60Qx_116 = min_3_sysvq0asl(oldLen_0, newCap_2);
            copyMem_0_sysvq0asl(((void*)(&(*p_50).data_0[IL64(0)])), ((void*)(&(*(*s_51).more_0).data_0[IL64(0)])), X60Qx_116);}}
        (*s_51).more_0 = p_50;
        (*((NU8*)(&(*s_51).bytes_0))) = ((NU8)((NI64)IL64(255)));
        NI64 X60Qx_117 = min_3_sysvq0asl(oldLen_0, ((NI64)IL64(7)));
        copyMem_0_sysvq0asl(((void*)((NC8*)((NU64)(((NU64)(&(*s_51).bytes_0)) + 1ull)))), ((void*)(&(*p_50).data_0[IL64(0)])), X60Qx_117);}}
    else {
      {
        if (isHeap_0){
          {
            LongString_0_sysvq0asl* old_3 = (*s_51).more_0;
            NB8 X60Qx_118 = arcDec_0_sysvq0asl((&(*old_3).rc_0));
            if (X60Qx_118){
              {
                dealloc_1_sysvq0asl(((void*)old_3));}}}}
        oomHandler_0_sysvq0asl(((NI64)(((NI64)IL64(24)) + newCap_2)));
        (*s_51).bytes_0 = ((NU64)21760775509248519ull);
        (*s_51).more_0 = NIM_NIL;}}}
  X60QL_107: ;}
void transitionToLong_0_sysvq0asl(string_0_sysvq0asl* s_52, NI64 sl_5, NI64 newLen_8){
  NI64 X60Qx_119 = ssResize_0_sysvq0asl(newLen_8);
  NI64 X60Qx_120 = max_3_sysvq0asl(newLen_8, X60Qx_119);
  NI64 newCap_3 = growCap_0_sysvq0asl(newLen_8, X60Qx_120);
  LongString_0_sysvq0asl* p_51 = allocLong_0_sysvq0asl(newCap_3);
  if ((!(p_51 == NIM_NIL))){
    {
      initLongString_0_sysvq0asl(p_51, newLen_8, newCap_3);
      copyMem_0_sysvq0asl(((void*)(&(*p_51).data_0[IL64(0)])), ((void*)((NC8*)((NU64)(((NU64)(&(*s_52).bytes_0)) + 1ull)))), sl_5);
      (*s_52).more_0 = p_51;
      (*((NU8*)(&(*s_52).bytes_0))) = ((NU8)((NI64)IL64(255)));
      NI64 X60Qx_121 = min_3_sysvq0asl(sl_5, ((NI64)IL64(7)));
      copyMem_0_sysvq0asl(((void*)((NC8*)((NU64)(((NU64)(&(*s_52).bytes_0)) + 1ull)))), ((void*)(&(*p_51).data_0[IL64(0)])), X60Qx_121);}}
  else {
    {
      oomHandler_0_sysvq0asl(((NI64)(((NI64)IL64(24)) + newCap_3)));
      (*s_52).bytes_0 = ((NU64)21760775509248519ull);
      (*s_52).more_0 = NIM_NIL;}}}
NC8* beginStore_0_sysvq0asl(string_0_sysvq0asl* s_55, NI64 newLen_9, NI64 start_2){
  NC8* result_140;
  NI64 sl_14 = ssLenOf_0_sysvq0asl((*s_55).bytes_0);
  NI64 X60Qx_127;
  if (((NI64)IL64(14)) < sl_14){
    {
      X60Qx_127 = (*(*s_55).more_0).fullLen_0;}}
  else {
    {
      X60Qx_127 = sl_14;}}
  NI64 curLen_0 = X60Qx_127;
  if ((!(newLen_9 <= ((NI64)IL64(14))))){
    goto XC2QXB4Qcl_3;}
  XC2QXB4Qcz_4: ;
  if ((!(sl_14 <= ((NI64)IL64(14))))){
    goto XC2QXB4Qcl_3;}
  XC2QXB4Qct_1: ;
  {
    if ((!(newLen_9 == curLen_0))){
      {
        (*((NU8*)(&(*s_55).bytes_0))) = ((NU8)newLen_9);}}
    result_140 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*s_55).bytes_0)) + 1ull)))) + ((NU64)start_2))));}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    if (sl_14 <= ((NI64)IL64(14))){
      {
        transitionToLong_0_sysvq0asl(s_55, curLen_0, newLen_9);
        result_140 = ((NC8*)((NU64)(((NU64)(&(*(*s_55).more_0).data_0[IL64(0)])) + ((NU64)start_2))));}}
    else {
      {
        ensureUniqueLong_0_sysvq0asl(s_55, curLen_0, newLen_9);
        result_140 = ((NC8*)((NU64)(((NU64)(&(*(*s_55).more_0).data_0[IL64(0)])) + ((NU64)start_2))));}}}
  XC2QXB4Qce_2: ;
  return result_140;}
string_0_sysvq0asl borrowCStringUnsafe_0_sysvq0asl(NC8* s_69, NI64 l_0){
  string_0_sysvq0asl result_176;
  nimStrWasMoved((&result_176));
  result_176 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  if (l_0 <= IL64(0)){
    {
      return result_176;}}
  if (l_0 <= ((NI64)IL64(14))){
    {
      (*((NU8*)(&result_176.bytes_0))) = ((NU8)l_0);
      copyMem_0_sysvq0asl(((void*)((NC8*)((NU64)(((NU64)(&result_176.bytes_0)) + 1ull)))), ((void*)s_69), l_0);}}
  else {
    {
      LongString_0_sysvq0asl* p_57 = allocLong_0_sysvq0asl(l_0);
      if ((!(p_57 == NIM_NIL))){
        {
          initLongString_0_sysvq0asl(p_57, l_0, l_0);
          copyMem_0_sysvq0asl(((void*)(&(*p_57).data_0[IL64(0)])), ((void*)s_69), l_0);
          result_176.more_0 = p_57;
          (*((NU8*)(&result_176.bytes_0))) = ((NU8)((NI64)IL64(255)));
          copyMem_0_sysvq0asl(((void*)((NC8*)((NU64)(((NU64)(&result_176.bytes_0)) + 1ull)))), ((void*)(&(*p_57).data_0[IL64(0)])), ((NI64)IL64(7)));}}
      else {
        {
          oomHandler_0_sysvq0asl(((NI64)(((NI64)IL64(24)) + l_0)));
          result_176.bytes_0 = ((NU64)21760775509248519ull);
          result_176.more_0 = NIM_NIL;}}}}
  return result_176;}
string_0_sysvq0asl nimBorrowCStringUnsafe(NC8* s_70){
  string_0_sysvq0asl result_177;
  {
    {
      (*(&result_177)).bytes_0 = ((NU64)IL64(0));
      returnLabelX60Qh_1470: ;}}
  NI64 X60Qx_193;
  {
    {
      if (((void*)s_70) == NIM_NIL){
        {
          X60Qx_193 = IL64(0);}}
      else {
        {
          size_t X60QxX60Qh_1473;
          {
            {
              NI64 iX60Qh_1477 = IL64(0);
              while (NIM_TRUE){
                {
                  if ((!(s_70[iX60Qh_1477] == (NC8)'\000'))){
                    {
                      iX60Qh_1477 = ((NI64)(iX60Qh_1477 + IL64(1)));}}
                  else {
                    {
                      goto XC2QXB4QlxX60Qh_1478;}}}}
              XC2QXB4QlxX60Qh_1478: ;
              X60QxX60Qh_1473 = ((size_t)iX60Qh_1477);
              returnLabelX60Qh_1479: ;}}
          X60Qx_193 = ((NI64)X60QxX60Qh_1473);}}
      returnLabelX60Qh_1474: ;}}
  result_177 = borrowCStringUnsafe_0_sysvq0asl(s_70, X60Qx_193);
  return result_177;}
NI64 viewLen_0_sysvq0asl(NI64 first_2, NI64 last_1){
  NI64 result_195;
  if (last_1 < first_2){
    {
      return IL64(0);}}
  NU64 d_2 = ((NU64)(((NU64)last_1) - ((NU64)first_2)));
  if (((NU64)((NI64)IL64(4611686018427387903))) <= d_2){
    {
      oomHandler_0_sysvq0asl(((NI64)IL64(9223372036854775807)));
      result_195 = IL64(0);}}
  else {
    {
      result_195 = ((NI64)(((NI64)d_2) + IL64(1)));}}
  return result_195;}
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1){
  NB8 result_199;
  NI64 X60Qx_198 = __atomic_load_n((&(*memLoc_1)), __ATOMIC_ACQUIRE);
  if (X60Qx_198 == IL64(0)){
    {
      result_199 = NIM_TRUE;}}
  else {
    {
      NI64 X60Qx_199 = __atomic_sub_fetch((&(*memLoc_1)), IL64(1), __ATOMIC_SEQ_CST);
      result_199 = (X60Qx_199 < IL64(0));}}
  return result_199;}
static inline NB8 arcIsUnique_0_sysvq0asl(NI64* memLoc_2){
  NB8 result_200;
  NI64 X60Qx_200 = __atomic_load_n((&(*memLoc_2)), __ATOMIC_ACQUIRE);
  result_200 = (X60Qx_200 == IL64(0));
  return result_200;}
void writeErr_0_sysvq0asl(string_0_sysvq0asl s_76){
  NC8* X60Qx_201;
  {
    {
      NI64 X60QxX60Qh_1557;
      {
        NU64 bytesX60Qh_1559 = (*(&s_76)).bytes_0;
        {
          X60QxX60Qh_1557 = ((NI64)((NU64)(bytesX60Qh_1559 & 255ull)));
          returnLabelX60Qh_1561: ;}}
      if (((NI64)IL64(14)) < X60QxX60Qh_1557){
        {
          X60Qx_201 = ((NC8*)((NU64)(((NU64)(&(*(*(&s_76)).more_0).data_0[IL64(0)])) + ((NU64)IL64(0)))));}}
      else {
        {
          X60Qx_201 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*(&s_76)).bytes_0)) + 1ull)))) + ((NU64)IL64(0)))));}}
      returnLabelX60Qh_1558: ;}}
  NI64 X60Qx_202;
  {
    {
      {
        NU64 bytesX60Qh_1565 = s_76.bytes_0;
        {
          X60Qx_202 = ((NI64)((NU64)(bytesX60Qh_1565 & 255ull)));
          returnLabelX60Qh_1567: ;}}
      if (((NI64)IL64(14)) < X60Qx_202){
        {
          X60Qx_202 = (*s_76.more_0).fullLen_0;}}
      returnLabelX60Qh_1564: ;}}
  NI64 X60Qx_203 = cWriteErr_0_sysvq0asl(((NI32)IL64(2)), ((void*)X60Qx_201), ((NU64)X60Qx_202));}
void writeErr_2_sysvq0asl(NI64 x_344){
  string_0_sysvq0asl X60Qx_205;
  {
    {
      {
        {
          (*(&X60Qx_205)).bytes_0 = ((NU64)IL64(0));
          returnLabelX60Qh_1572: ;}}
      X60Qx_205 = (string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      ;
      {
        {
          NumBuffer_0_sysvq0asl bufX60Qh_1575;
          openArray_0_Ijk0jkw1_sysvq0asl X60QxX60Qh_1576;
          {
            {
              NU64 X60QxX60Qh_1581;
              if (x_344 < IL64(0)){
                {
                  X60QxX60Qh_1581 = ((NU64)(((NU64)0ull) - ((NU64)x_344)));}}
              else {
                {
                  X60QxX60Qh_1581 = ((NU64)x_344);}}
              NU64 magnitudeX60Qh_1582 = X60QxX60Qh_1581;
              NI64 offsetX60Qh_1583 = fmtInner_0_sysvq0asl(magnitudeX60Qh_1582, (&(*(&bufX60Qh_1575)).buf_0));
              if ((!(x_344 < IL64(0)))){
                goto XC2QXB4QceX60Qh_1586;}
              XC2QXB4QczX60Qh_1584: ;
              if ((!(IL64(1) <= offsetX60Qh_1583))){
                goto XC2QXB4QceX60Qh_1586;}
              XC2QXB4QctX60Qh_1585: ;
              {
                offsetX60Qh_1583 = ((NI64)(offsetX60Qh_1583 - IL64(1)));
                (*(&bufX60Qh_1575)).buf_0.a[offsetX60Qh_1583] = (NC8)'-';}
              XC2QXB4QceX60Qh_1586: ;
              openArray_0_Ijk0jkw1_sysvq0asl X60QxX60Qh_1587;
              {
                X60Qt_0_IAarrayAcS8ZS20_sysvq0asl* xX60Qh_1589 = (&(*(&bufX60Qh_1575)).buf_0);
                {
                  if (((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)){
                    {
                      X60QxX60Qh_1587 = (openArray_0_Ijk0jkw1_sysvq0asl){
                        .a_0 = NIM_NIL, .len_0 = IL64(0)}
                      ;}}
                  else {
                    {
                      X60QxX60Qh_1587 = (openArray_0_Ijk0jkw1_sysvq0asl){
                        .a_0 = ((NC8*)(&(*xX60Qh_1589))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
                      ;}}
                  returnLabelX60Qh_1591: ;}}
              {
                NI64 lastX60Qh_1594 = ((NI64)(((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) - IL64(1)));
                {
                  NI64 X60QxX60Qh_1596 = viewLen_0_sysvq0asl(offsetX60Qh_1583, lastX60Qh_1594);
                  X60QxX60Qh_1576 = (openArray_0_Ijk0jkw1_sysvq0asl){
                    .a_0 = ((NC8*)((NU64)(((NU64)X60QxX60Qh_1587.a_0) + ((NU64)((NI64)(offsetX60Qh_1583 * sizeof(NC8))))))), .len_0 = X60QxX60Qh_1596}
                  ;
                  returnLabelX60Qh_1597: ;}}
              returnLabelX60Qh_1588: ;}}
          {
            {
              if (IL64(0) < X60QxX60Qh_1576.len_0){
                {
                  NI64 startX60Qh_1600;
                  {
                    string_0_sysvq0asl sX60Qh_1604 = (*(&X60Qx_205));
                    {
                      startX60Qh_1600 = ssLenOf_0_sysvq0asl(sX60Qh_1604.bytes_0);
                      if (((NI64)IL64(14)) < startX60Qh_1600){
                        {
                          startX60Qh_1600 = (*sX60Qh_1604.more_0).fullLen_0;}}
                      returnLabelX60Qh_1606: ;}}
                  NC8* X60QxX60Qh_1601 = beginStore_0_sysvq0asl((&X60Qx_205), ((NI64)(startX60Qh_1600 + X60QxX60Qh_1576.len_0)), startX60Qh_1600);
                  NC8* X60QxX60Qh_1602;
                  {
                    {
                      X60QxX60Qh_1602 = (&X60QxX60Qh_1576.a_0[IL64(0)]);
                      returnLabelX60Qh_1610: ;}}
                  {
                    void* destX60Qh_1611 = ((void*)X60QxX60Qh_1601);
                    void* srcX60Qh_1612 = ((void*)(&(*X60QxX60Qh_1602)));
                    NI64 sizeX60Qh_1613 = X60QxX60Qh_1576.len_0;
                    {
                      memcpy(destX60Qh_1611, srcX60Qh_1612, ((size_t)sizeX60Qh_1613));
                      returnLabelX60Qh_1614: ;}}
                  if (startX60Qh_1600 < ((NI64)IL64(7))){
                    {
                      {
                        {
                          NI64 X60QxX60Qh_1616 = ssLenOf_0_sysvq0asl((*(&X60Qx_205)).bytes_0);
                          if (((NI64)IL64(14)) < X60QxX60Qh_1616){
                            {
                              copyMem_0_sysvq0asl(((void*)((NC8*)((NU64)(((NU64)(&(*(&X60Qx_205)).bytes_0)) + 1ull)))), ((void*)(&(*(*(&X60Qx_205)).more_0).data_0[IL64(0)])), ((NI64)IL64(7)));}}
                          returnLabelX60Qh_1617: ;}}}}}}
              returnLabelX60Qh_1603: ;}}
          returnLabelX60Qh_1577: ;}}
      returnLabelX60Qh_1570: ;}}
  {
    string_0_sysvq0asl sX60Qh_1618 = X60Qx_205;
    {
      NC8* X60QxX60Qh_1619;
      {
        {
          NI64 X60QxX60Qh_1626;
          {
            NU64 bytesX60Qh_1628 = (*(&sX60Qh_1618)).bytes_0;
            {
              X60QxX60Qh_1626 = ((NI64)((NU64)(bytesX60Qh_1628 & 255ull)));
              returnLabelX60Qh_1630: ;}}
          if (((NI64)IL64(14)) < X60QxX60Qh_1626){
            {
              X60QxX60Qh_1619 = ((NC8*)((NU64)(((NU64)(&(*(*(&sX60Qh_1618)).more_0).data_0[IL64(0)])) + ((NU64)IL64(0)))));}}
          else {
            {
              X60QxX60Qh_1619 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*(&sX60Qh_1618)).bytes_0)) + 1ull)))) + ((NU64)IL64(0)))));}}
          returnLabelX60Qh_1627: ;}}
      NI64 X60QxX60Qh_1620;
      {
        {
          {
            NU64 bytesX60Qh_1634 = sX60Qh_1618.bytes_0;
            {
              X60QxX60Qh_1620 = ((NI64)((NU64)(bytesX60Qh_1634 & 255ull)));
              returnLabelX60Qh_1636: ;}}
          if (((NI64)IL64(14)) < X60QxX60Qh_1620){
            {
              X60QxX60Qh_1620 = (*sX60Qh_1618.more_0).fullLen_0;}}
          returnLabelX60Qh_1633: ;}}
      NI64 X60QxX60Qh_1621 = cWriteErr_0_sysvq0asl(((NI32)IL64(2)), ((void*)X60QxX60Qh_1619), ((NU64)X60QxX60Qh_1620));
      returnLabelX60Qh_1622: ;}}
  {
    {
      NI64 X60QxX60Qh_1638;
      {
        NU64 bytesX60Qh_1640 = X60Qx_205.bytes_0;
        {
          X60QxX60Qh_1638 = ((NI64)((NU64)(bytesX60Qh_1640 & 255ull)));
          returnLabelX60Qh_1642: ;}}
      if (X60QxX60Qh_1638 == ((NI64)IL64(255))){
        {
          destroyHeapStr_0_sysvq0asl(X60Qx_205.more_0);}}
      returnLabelX60Qh_1639: ;}}}
void writeErr_3_sysvq0asl(NU64 x_345){
  string_0_sysvq0asl X60Qx_206;
  {
    {
      {
        {
          (*(&X60Qx_206)).bytes_0 = ((NU64)IL64(0));
          returnLabelX60Qh_1647: ;}}
      X60Qx_206 = (string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      ;
      {
        {
          NumBuffer_0_sysvq0asl bufX60Qh_1650;
          openArray_0_Ijk0jkw1_sysvq0asl X60QxX60Qh_1651;
          {
            {
              NI64 offsetX60Qh_1656 = fmtInner_0_sysvq0asl(x_345, (&(*(&bufX60Qh_1650)).buf_0));
              openArray_0_Ijk0jkw1_sysvq0asl X60QxX60Qh_1657;
              {
                X60Qt_0_IAarrayAcS8ZS20_sysvq0asl* xX60Qh_1659 = (&(*(&bufX60Qh_1650)).buf_0);
                {
                  if (((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)){
                    {
                      X60QxX60Qh_1657 = (openArray_0_Ijk0jkw1_sysvq0asl){
                        .a_0 = NIM_NIL, .len_0 = IL64(0)}
                      ;}}
                  else {
                    {
                      X60QxX60Qh_1657 = (openArray_0_Ijk0jkw1_sysvq0asl){
                        .a_0 = ((NC8*)(&(*xX60Qh_1659))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
                      ;}}
                  returnLabelX60Qh_1661: ;}}
              {
                NI64 lastX60Qh_1664 = ((NI64)(((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) - IL64(1)));
                {
                  NI64 X60QxX60Qh_1666 = viewLen_0_sysvq0asl(offsetX60Qh_1656, lastX60Qh_1664);
                  X60QxX60Qh_1651 = (openArray_0_Ijk0jkw1_sysvq0asl){
                    .a_0 = ((NC8*)((NU64)(((NU64)X60QxX60Qh_1657.a_0) + ((NU64)((NI64)(offsetX60Qh_1656 * sizeof(NC8))))))), .len_0 = X60QxX60Qh_1666}
                  ;
                  returnLabelX60Qh_1667: ;}}
              returnLabelX60Qh_1658: ;}}
          {
            {
              if (IL64(0) < X60QxX60Qh_1651.len_0){
                {
                  NI64 startX60Qh_1670;
                  {
                    string_0_sysvq0asl sX60Qh_1674 = (*(&X60Qx_206));
                    {
                      startX60Qh_1670 = ssLenOf_0_sysvq0asl(sX60Qh_1674.bytes_0);
                      if (((NI64)IL64(14)) < startX60Qh_1670){
                        {
                          startX60Qh_1670 = (*sX60Qh_1674.more_0).fullLen_0;}}
                      returnLabelX60Qh_1676: ;}}
                  NC8* X60QxX60Qh_1671 = beginStore_0_sysvq0asl((&X60Qx_206), ((NI64)(startX60Qh_1670 + X60QxX60Qh_1651.len_0)), startX60Qh_1670);
                  NC8* X60QxX60Qh_1672;
                  {
                    {
                      X60QxX60Qh_1672 = (&X60QxX60Qh_1651.a_0[IL64(0)]);
                      returnLabelX60Qh_1680: ;}}
                  {
                    void* destX60Qh_1681 = ((void*)X60QxX60Qh_1671);
                    void* srcX60Qh_1682 = ((void*)(&(*X60QxX60Qh_1672)));
                    NI64 sizeX60Qh_1683 = X60QxX60Qh_1651.len_0;
                    {
                      memcpy(destX60Qh_1681, srcX60Qh_1682, ((size_t)sizeX60Qh_1683));
                      returnLabelX60Qh_1684: ;}}
                  if (startX60Qh_1670 < ((NI64)IL64(7))){
                    {
                      {
                        {
                          NI64 X60QxX60Qh_1686 = ssLenOf_0_sysvq0asl((*(&X60Qx_206)).bytes_0);
                          if (((NI64)IL64(14)) < X60QxX60Qh_1686){
                            {
                              copyMem_0_sysvq0asl(((void*)((NC8*)((NU64)(((NU64)(&(*(&X60Qx_206)).bytes_0)) + 1ull)))), ((void*)(&(*(*(&X60Qx_206)).more_0).data_0[IL64(0)])), ((NI64)IL64(7)));}}
                          returnLabelX60Qh_1687: ;}}}}}}
              returnLabelX60Qh_1673: ;}}
          returnLabelX60Qh_1652: ;}}
      returnLabelX60Qh_1645: ;}}
  {
    string_0_sysvq0asl sX60Qh_1688 = X60Qx_206;
    {
      NC8* X60QxX60Qh_1689;
      {
        {
          NI64 X60QxX60Qh_1696;
          {
            NU64 bytesX60Qh_1698 = (*(&sX60Qh_1688)).bytes_0;
            {
              X60QxX60Qh_1696 = ((NI64)((NU64)(bytesX60Qh_1698 & 255ull)));
              returnLabelX60Qh_1700: ;}}
          if (((NI64)IL64(14)) < X60QxX60Qh_1696){
            {
              X60QxX60Qh_1689 = ((NC8*)((NU64)(((NU64)(&(*(*(&sX60Qh_1688)).more_0).data_0[IL64(0)])) + ((NU64)IL64(0)))));}}
          else {
            {
              X60QxX60Qh_1689 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*(&sX60Qh_1688)).bytes_0)) + 1ull)))) + ((NU64)IL64(0)))));}}
          returnLabelX60Qh_1697: ;}}
      NI64 X60QxX60Qh_1690;
      {
        {
          {
            NU64 bytesX60Qh_1704 = sX60Qh_1688.bytes_0;
            {
              X60QxX60Qh_1690 = ((NI64)((NU64)(bytesX60Qh_1704 & 255ull)));
              returnLabelX60Qh_1706: ;}}
          if (((NI64)IL64(14)) < X60QxX60Qh_1690){
            {
              X60QxX60Qh_1690 = (*sX60Qh_1688.more_0).fullLen_0;}}
          returnLabelX60Qh_1703: ;}}
      NI64 X60QxX60Qh_1691 = cWriteErr_0_sysvq0asl(((NI32)IL64(2)), ((void*)X60QxX60Qh_1689), ((NU64)X60QxX60Qh_1690));
      returnLabelX60Qh_1692: ;}}
  {
    {
      NI64 X60QxX60Qh_1708;
      {
        NU64 bytesX60Qh_1710 = X60Qx_206.bytes_0;
        {
          X60QxX60Qh_1708 = ((NI64)((NU64)(bytesX60Qh_1710 & 255ull)));
          returnLabelX60Qh_1712: ;}}
      if (X60QxX60Qh_1708 == ((NI64)IL64(255))){
        {
          destroyHeapStr_0_sysvq0asl(X60Qx_206.more_0);}}
      returnLabelX60Qh_1709: ;}}}
void __attribute__((noreturn)) die_0_sysvq0asl(NI32 value_0){
  {
    NI64 codeX60Qh_1713 = ((NI64)value_0);
    {
      gExitFlush_0_sysvq0asl();
      cExitSys_0_sysvq0asl(((NI32)codeX60Qh_1713));
      returnLabelX60Qh_1714: ;}}}
static inline NI64 nimIcheckAB(NI64 i_21, NI64 a_76, NI64 b_24){
  NI64 result_201;
  if ((!(a_76 <= i_21))){
    goto XC2QXB4Qcl_3;}
  XC2QXB4Qcz_4: ;
  if ((!(i_21 <= b_24))){
    goto XC2QXB4Qcl_3;}
  XC2QXB4Qct_1: ;
  {
    result_201 = ((NI64)(i_21 - a_76));}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    result_201 = IL64(0);
    raiseIndexError3_0_Ice8haj1_sysvq0asl(i_21, a_76, b_24);}
  XC2QXB4Qce_2: ;
  return result_201;}
static inline NI64 nimIcheckB(NI64 i_22, NI64 b_25){
  NI64 result_202;
  if ((!(IL64(0) <= i_22))){
    goto XC2QXB4Qcl_3;}
  XC2QXB4Qcz_4: ;
  if ((!(i_22 <= b_25))){
    goto XC2QXB4Qcl_3;}
  XC2QXB4Qct_1: ;
  {
    result_202 = i_22;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    result_202 = IL64(0);
    raiseIndexError3_0_Ice8haj1_sysvq0asl(i_22, IL64(0), b_25);}
  XC2QXB4Qce_2: ;
  return result_202;}
static inline NU64 nimUcheckAB(NU64 i_23, NU64 a_77, NU64 b_26){
  NU64 result_203;
  result_203 = ((NU64)(i_23 - a_77));
  if (b_26 < result_203){
    {
      raiseIndexError3_0_Ils6gq61_sysvq0asl(i_23, a_77, b_26);}}
  return result_203;}
static inline NU64 nimUcheckB(NU64 i_24, NU64 b_27){
  NU64 result_204;
  result_204 = i_24;
  if (b_27 < result_204){
    {
      raiseIndexError3_0_Ils6gq61_sysvq0asl(i_24, ((NU64)IL64(0)), b_27);}}
  return result_204;}
static inline void nimInvalidObjConv(string_0_sysvq0asl name_0){
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 7235433442201987582ull, .more_0 = (&strlit_0_I9024032308402855447_sysvq0asl)}
  );
  {
    string_0_sysvq0asl sX60Qh_1715 = name_0;
    {
      NC8* X60QxX60Qh_1716;
      {
        {
          NI64 X60QxX60Qh_1723;
          {
            NU64 bytesX60Qh_1725 = (*(&sX60Qh_1715)).bytes_0;
            {
              X60QxX60Qh_1723 = ((NI64)((NU64)(bytesX60Qh_1725 & 255ull)));
              returnLabelX60Qh_1727: ;}}
          if (((NI64)IL64(14)) < X60QxX60Qh_1723){
            {
              X60QxX60Qh_1716 = ((NC8*)((NU64)(((NU64)(&(*(*(&sX60Qh_1715)).more_0).data_0[IL64(0)])) + ((NU64)IL64(0)))));}}
          else {
            {
              X60QxX60Qh_1716 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*(&sX60Qh_1715)).bytes_0)) + 1ull)))) + ((NU64)IL64(0)))));}}
          returnLabelX60Qh_1724: ;}}
      NI64 X60QxX60Qh_1717;
      {
        {
          {
            NU64 bytesX60Qh_1731 = sX60Qh_1715.bytes_0;
            {
              X60QxX60Qh_1717 = ((NI64)((NU64)(bytesX60Qh_1731 & 255ull)));
              returnLabelX60Qh_1733: ;}}
          if (((NI64)IL64(14)) < X60QxX60Qh_1717){
            {
              X60QxX60Qh_1717 = (*sX60Qh_1715.more_0).fullLen_0;}}
          returnLabelX60Qh_1730: ;}}
      NI64 X60QxX60Qh_1718 = cWriteErr_0_sysvq0asl(((NI32)IL64(2)), ((void*)X60QxX60Qh_1716), ((NU64)X60QxX60Qh_1717));
      returnLabelX60Qh_1719: ;}}
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2561ull, .more_0 = NIM_NIL}
  );
  {
    NI32 valueX60Qh_1734 = ((NI32)IL64(1));
    {
      {
        NI64 codeX60Qh_1736 = ((NI64)valueX60Qh_1734);
        {
          gExitFlush_0_sysvq0asl();
          cExitSys_0_sysvq0asl(((NI32)codeX60Qh_1736));
          returnLabelX60Qh_1737: ;}}
      returnLabelX60Qh_1735: ;}}}
static inline void nimChckNilDisp(void* p_32){
  if (p_32 == NIM_NIL){
    {
      writeErr_0_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 2338616626601092094ull, .more_0 = (&strlit_0_I9539980964424671541_sysvq0asl)}
      );
      {
        NI32 valueX60Qh_1738 = ((NI32)IL64(1));
        {
          {
            NI64 codeX60Qh_1740 = ((NI64)valueX60Qh_1738);
            {
              gExitFlush_0_sysvq0asl();
              cExitSys_0_sysvq0asl(((NI32)codeX60Qh_1740));
              returnLabelX60Qh_1741: ;}}
          returnLabelX60Qh_1739: ;}}}}}
void* nimLoadLibrary(NC8* path_2){
  void* result_206;
  int flags_1 = ((NI32)IL64(2));
  result_206 = dlopen_0_sysvq0asl(path_2, flags_1);
  return result_206;}
void* nimGetProcAddr(void* lib_3, NC8* name_3){
  void* result_207;
  result_207 = dlsym_0_sysvq0asl(lib_3, name_3);
  if (result_207 == NIM_NIL){
    {
      {
        {
          writeErr_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 7935452960416293886ull, .more_0 = (&strlit_0_I6398979095736880414_sysvq0asl)}
          );
          {
            {
              NI64 nX60Qh_1806 = IL64(0);
              NC8* pX60Qh_1807 = ((NC8*)name_3);
              while (NIM_TRUE){
                {
                  if ((!(pX60Qh_1807[nX60Qh_1806] == (NC8)'\000'))){
                    {
                      nX60Qh_1806 = ((NI64)(nX60Qh_1806 + IL64(1)));}}
                  else {
                    {
                      goto XC2QXB4QlxX60Qh_1808;}}}}
              XC2QXB4QlxX60Qh_1808: ;
              NI64 X60QxX60Qh_1809 = cWriteErr_0_sysvq0asl(((NI32)IL64(2)), ((void*)pX60Qh_1807), ((NU64)nX60Qh_1806));
              returnLabelX60Qh_1810: ;}}
          writeErr_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 2561ull, .more_0 = NIM_NIL}
          );
          {
            NI32 valueX60Qh_1811 = ((NI32)IL64(1));
            {
              {
                NI64 codeX60Qh_1813 = ((NI64)valueX60Qh_1811);
                {
                  gExitFlush_0_sysvq0asl();
                  cExitSys_0_sysvq0asl(((NI32)codeX60Qh_1813));
                  returnLabelX60Qh_1814: ;}}
              returnLabelX60Qh_1812: ;}}
          returnLabelX60Qh_1804: ;}}}}
  return result_207;}
void* nimDynlibLoadStep(void* prev_0, NC8* cand_0){
  void* result_208;
  if ((!(prev_0 == NIM_NIL))){
    {
      result_208 = prev_0;}}
  else {
    {
      {
        {
          int flagsX60Qh_1817 = ((NI32)IL64(2));
          result_208 = dlopen_0_sysvq0asl(cand_0, flagsX60Qh_1817);
          returnLabelX60Qh_1818: ;}}}}
  return result_208;}
void* nimDynlibCheck(void* lib_4, NC8* path_3){
  void* result_209;
  if (lib_4 == NIM_NIL){
    {
      writeErr_0_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 7935452960416293886ull, .more_0 = (&strlit_0_I2663137925592283371_sysvq0asl)}
      );
      {
        {
          NI64 nX60Qh_1820 = IL64(0);
          NC8* pX60Qh_1821 = ((NC8*)path_3);
          while (NIM_TRUE){
            {
              if ((!(pX60Qh_1821[nX60Qh_1820] == (NC8)'\000'))){
                {
                  nX60Qh_1820 = ((NI64)(nX60Qh_1820 + IL64(1)));}}
              else {
                {
                  goto XC2QXB4QlxX60Qh_1822;}}}}
          XC2QXB4QlxX60Qh_1822: ;
          NI64 X60QxX60Qh_1823 = cWriteErr_0_sysvq0asl(((NI32)IL64(2)), ((void*)pX60Qh_1821), ((NU64)nX60Qh_1820));
          returnLabelX60Qh_1824: ;}}
      writeErr_0_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 2561ull, .more_0 = NIM_NIL}
      );
      {
        NI32 valueX60Qh_1825 = ((NI32)IL64(1));
        {
          {
            NI64 codeX60Qh_1827 = ((NI64)valueX60Qh_1825);
            {
              gExitFlush_0_sysvq0asl();
              cExitSys_0_sysvq0asl(((NI32)codeX60Qh_1827));
              returnLabelX60Qh_1828: ;}}
          returnLabelX60Qh_1826: ;}}}}
  result_209 = lib_4;
  return result_209;}
static inline void listAdd_0_Ik4wxhz_sysvq0asl(SmallChunk_0_sysvq0asl** head_5, SmallChunk_0_sysvq0asl* c_44){
  (*c_44).next_0 = (*head_5);
  if ((!((*head_5) == NIM_NIL))){
    {
      (*(*head_5)).prev_0 = c_44;}}
  (*head_5) = c_44;}
static inline void listRemove_0_Ibzev091_sysvq0asl(SmallChunk_0_sysvq0asl** head_6, SmallChunk_0_sysvq0asl* c_45){
  if (c_45 == (*head_6)){
    {
      (*head_6) = (*c_45).next_0;
      if ((!((*head_6) == NIM_NIL))){
        {
          (*(*head_6)).prev_0 = NIM_NIL;}}}}
  else {
    {
      (*(*c_45).prev_0).next_0 = (*c_45).next_0;
      if ((!((*c_45).next_0 == NIM_NIL))){
        {
          (*(*c_45).next_0).prev_0 = (*c_45).prev_0;}}}}
  (*c_45).next_0 = NIM_NIL;
  (*c_45).prev_0 = NIM_NIL;}
N_NOINLINE void raiseIndexError3_0_Ice8haj1_sysvq0asl(NI64 i_78, NI64 a_93, NI64 b_40){
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 8007532514336729598ull, .more_0 = (&strlit_0_I7354798776596304623_sysvq0asl)}
  );
  writeErr_2_sysvq0asl(i_78);
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2336921205458477063ull, .more_0 = NIM_NIL}
  );
  writeErr_2_sysvq0asl(a_93);
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 3026434ull, .more_0 = NIM_NIL}
  );
  writeErr_2_sysvq0asl(b_40);
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2561ull, .more_0 = NIM_NIL}
  );
  die_0_sysvq0asl(((NI32)IL64(1)));}
N_NOINLINE void raiseIndexError3_0_Ils6gq61_sysvq0asl(NU64 i_79, NU64 a_94, NU64 b_41){
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 8007532514336729598ull, .more_0 = (&strlit_0_I7354798776596304623_sysvq0asl)}
  );
  writeErr_3_sysvq0asl(i_79);
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2336921205458477063ull, .more_0 = NIM_NIL}
  );
  writeErr_3_sysvq0asl(a_94);
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 3026434ull, .more_0 = NIM_NIL}
  );
  writeErr_3_sysvq0asl(b_41);
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2561ull, .more_0 = NIM_NIL}
  );
  die_0_sysvq0asl(((NI32)IL64(1)));}
void X60Qini_0_sysvq0asl(void){
  if (X60QiniGuard_0_sysvq0asl){
    return;}
  X60QiniGuard_0_sysvq0asl = NIM_TRUE;
  {
    {
      {
        {
          if ((!((*(&allocator_0_sysvq0asl)).regionHandle_0 == NIM_NIL))){
            {
              goto returnLabelX60Qh_2275;}}
          {
            {
              while (NIM_TRUE){
                {
                  NI64 X60QxX60Qh_2276 = __atomic_exchange_n((&regionPoolLock_0_sysvq0asl), IL64(1), __ATOMIC_ACQUIRE);
                  if ((!(X60QxX60Qh_2276 == IL64(0)))){
                    {
                      while (NIM_TRUE){
                        {
                          NI64 X60QxX60Qh_2277 = __atomic_load_n((&regionPoolLock_0_sysvq0asl), __ATOMIC_RELAXED);
                          if ((!(X60QxX60Qh_2277 == IL64(0)))){
                            {
                              }}
                          else {
                            {
                              goto XC2QXB4QlxX60Qh_2278;}}}}
                      XC2QXB4QlxX60Qh_2278: ;}}
                  else {
                    {
                      goto XC2QXB4QlxX60Qh_2279;}}}}
              XC2QXB4QlxX60Qh_2279: ;
              returnLabelX60Qh_2280: ;}}
          RegionHandle_0_sysvq0asl* handleX60Qh_2271 = regionPool_0_sysvq0asl;
          if ((!(handleX60Qh_2271 == NIM_NIL))){
            {
              regionPool_0_sysvq0asl = (*handleX60Qh_2271).next_0;}}
          {
            {
              __atomic_store_n((&regionPoolLock_0_sysvq0asl), IL64(0), __ATOMIC_RELEASE);
              returnLabelX60Qh_2281: ;}}
          if (handleX60Qh_2271 == NIM_NIL){
            {
              NI64 handleSizeX60Qh_2272;
              {
                NI64 xX60Qh_2282 = sizeof(RegionHandle_0_sysvq0asl);
                NI64 vX60Qh_2283 = ((NI64)IL64(4096));
                {
                  handleSizeX60Qh_2272 = ((NI64)(((NI64)(xX60Qh_2282 + ((NI64)(vX60Qh_2283 - IL64(1))))) & ((NI64) ~ ((NI64)(vX60Qh_2283 - IL64(1))))));
                  returnLabelX60Qh_2285: ;}}
              void* X60QxX60Qh_2273;
              {
                {
                  X60QxX60Qh_2273 = mmap_0_sysvq0asl(NIM_NIL, ((size_t)handleSizeX60Qh_2272), ((int)((NI64)(((NI64)IL64(1)) | ((NI64)IL64(2))))), ((int)((NI64)(((NI64)(((NI64)IL64(32)) | ((NI64)IL64(2)))) | ((NI64)IL64(0))))), ((int)IL64(-1)), IL64(0));
                  {
                    if (X60QxX60Qh_2273 == NIM_NIL){
                      {
                        goto X60QLX60Qh_2288;}}
                    {
                      if ((!(X60QxX60Qh_2273 == ((void*)IL64(-1))))){
                        {
                          goto X60QLX60Qh_2289;}}}
                    X60QLX60Qh_2288: ;
                    raiseOutOfMem_0_sysvq0asl();}
                  X60QLX60Qh_2289: ;
                  returnLabelX60Qh_2290: ;}}
              RegionHandle_0_sysvq0asl* newHandleX60Qh_2274 = ((RegionHandle_0_sysvq0asl*)X60QxX60Qh_2273);
              {
                void* destX60Qh_2291 = ((void*)newHandleX60Qh_2274);
                NI64 sizeX60Qh_2292 = sizeof(RegionHandle_0_sysvq0asl);
                {
                  memset(destX60Qh_2291, ((int)IL64(0)), ((size_t)sizeX60Qh_2292));
                  returnLabelX60Qh_2293: ;}}
              (*(&allocator_0_sysvq0asl)).regionHandle_0 = newHandleX60Qh_2274;}}
          else {
            {
              {
                MemRegion_0_sysvq0asl* destX60Qh_2294 = (&(*(&allocator_0_sysvq0asl)));
                MemRegion_0_sysvq0asl* sourceX60Qh_2295 = (&(*handleX60Qh_2271).region_0);
                {
                  {
                    void* destX60Qh_2297 = ((void*)destX60Qh_2294);
                    void* srcX60Qh_2298 = ((void*)sourceX60Qh_2295);
                    NI64 sizeX60Qh_2299 = sizeof(MemRegion_0_sysvq0asl);
                    {
                      memcpy(destX60Qh_2297, srcX60Qh_2298, ((size_t)sizeX60Qh_2299));
                      returnLabelX60Qh_2300: ;}}
                  {
                    void* destX60Qh_2301 = ((void*)sourceX60Qh_2295);
                    NI64 sizeX60Qh_2302 = sizeof(MemRegion_0_sysvq0asl);
                    {
                      memset(destX60Qh_2301, ((int)IL64(0)), ((size_t)sizeX60Qh_2302));
                      returnLabelX60Qh_2303: ;}}
                  returnLabelX60Qh_2296: ;}}}}
          returnLabelX60Qh_2275: ;}}
      returnLabelX60Qh_2269: ;}}
  {
    {
      (*(&exc_0_sysvq0asl)) = NIM_NIL;
      returnLabelX60Qh_2305: ;}}}
static void __attribute__((constructor)) init(void) {gExitFlush_0_sysvq0asl = nimNoopFlush_0_sysvq0asl;
oomHandler_0_sysvq0asl = continueAfterOutOfMem_0_sysvq0asl;
}

