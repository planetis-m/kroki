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
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef NU8 FileFlag_0_syn1lfpjv;

#define ffReadable_0_syn1lfpjv ((NU8)IL64(0))
#define ffWritable_0_syn1lfpjv ((NU8)IL64(1))
#define ffEof_0_syn1lfpjv ((NU8)IL64(2))
#define ffError_0_syn1lfpjv ((NU8)IL64(3))
#define ffUnbuf_0_syn1lfpjv ((NU8)IL64(4))
typedef struct seq_0_I7epg22_syn1lfpjv{
  NI64 len_0;
  NC8* data_0;}
seq_0_I7epg22_syn1lfpjv;
typedef struct FileObj_0_syn1lfpjv{
  int fd_0;
  NU8 flags_0;
  seq_0_I7epg22_syn1lfpjv wbuf_0;
  seq_0_I7epg22_syn1lfpjv rbuf_0;
  NI64 rpos_0;}
FileObj_0_syn1lfpjv;
typedef struct openArray_0_Is74e021_syn1lfpjv{
  NU8* a_0;
  NI64 len_0;}
openArray_0_Is74e021_syn1lfpjv;
typedef struct X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv{
  NI r_00;
  FileObj_0_syn1lfpjv d_00;}
X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv;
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
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct X60Qt_0_IAtupleSX45rrorX43ode0sysvq0aslSstring0R20_syn1lfpjv{
  ErrorCode_0_sysvq0asl fld_0;
  string_0_sysvq0asl fld_1;}
X60Qt_0_IAtupleSX45rrorX43ode0sysvq0aslSstring0R20_syn1lfpjv;
typedef struct X60Qt_0_IAtupleSX45rrorX43ode0sysvq0aslAiS64_syn1lfpjv{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43ode0sysvq0aslAiS64_syn1lfpjv;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl)(void);
NI64 sysWrite_0_syn1lfpjv(int fd_0, void* buf_0, NU64 n_0) __asm__(NIM_ASM_PREFIX "write");
static inline NI64 len_3_Irwqcn4_syn1lfpjv(seq_0_I7epg22_syn1lfpjv s_8);
static inline NC8* getQ_8_I4buju61X60Qbody_0_syn1lfpjv(seq_0_I7epg22_syn1lfpjv sX60Qb_9, NI64 iX60Qb_1);
void setLen_0_Ifg83xa1_syn1lfpjv(seq_0_I7epg22_syn1lfpjv* s_10, NI64 newLen_1);
void shrink_0_Ib39p9b1_syn1lfpjv(seq_0_I7epg22_syn1lfpjv* s_13, NI64 newLen_4);
static inline NB8 seqFenceEnter_0_Iy92phs1_syn1lfpjv(void);
void growUnsafeImpl_0_Iow8wmb1_syn1lfpjv(seq_0_I7epg22_syn1lfpjv* s_14, NI64 newLen_5);
static inline NI64 capInBytes_0_Isccluk1_syn1lfpjv(seq_0_I7epg22_syn1lfpjv s_16);
NB8 resize_0_Irimnxi1_syn1lfpjv(seq_0_I7epg22_syn1lfpjv* dest_2, NI64 addedElements_1);
extern string_0_sysvq0asl dollarQ_1_sysvq0asl(NI64 x_239);
extern NC8* readRawData_0_sysvq0asl(string_0_sysvq0asl* s_45, NI64 start_0);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_39);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
static inline void copyMem_0_sysvq0asl(void* dest_4, void* src_3, NI64 size_3);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern void* alloc_1_sysvq0asl(NI64 size_29);
extern NI64 allocatedSize_0_sysvq0asl(void* p_27);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_25, NI64 size_31);
extern void X60Qini_0_sysvq0asl(void);
extern void X60Qini_0_for2ybv4p1(void);
extern void X60Qini_0_comwsgwbr1(void);
extern void* allocFixed_0_sysvq0asl(NI64 size_32);
static inline void setExitFlush_0_sysvq0asl(X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl p_0);
extern X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl gExitFlush_0_sysvq0asl;
LongString_0_sysvq0asl const strlit_0_I17883998204239970631_syn1lfpjv = {
  .fullLen_0 = IL64(19), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "leave uninitialized"}
;
X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv* stdin_0_syn1lfpjv;
X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv* stdout_0_syn1lfpjv;
X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv* stderr_0_syn1lfpjv;
NB8 X60QiniGuard_0_syn1lfpjv;
NB8 rawWriteAll_0_syn1lfpjv(int fd_5, void* p_0, NI64 n_2){
  NB8 result_3;
  NI64 off_0 = IL64(0);
  while (NIM_TRUE){
    {
      if (off_0 < n_2){
        {
          NI64 k_0 = sysWrite_0_syn1lfpjv(fd_5, ((void*)((NI64)(((NI64)p_0) + off_0))), ((NU64)((NI64)(n_2 - off_0))));
          if (k_0 <= IL64(0)){
            {
              return NIM_FALSE;}}
          {
            {
              (*(&off_0)) = ((NI64)((*(&off_0)) + k_0));
              returnLabelX60Qh_31: ;}}}}
      else {
        {
          goto XC2QXB4Qlx_1;}}}}
  XC2QXB4Qlx_1: ;
  result_3 = NIM_TRUE;
  return result_3;}
void flushImpl_0_syn1lfpjv(FileObj_0_syn1lfpjv* fo_0){
  NI64 X60Qx_2 = len_3_Irwqcn4_syn1lfpjv((*fo_0).wbuf_0);
  if (IL64(0) < X60Qx_2){
    {
      NC8* X60Qx_3 = getQ_8_I4buju61X60Qbody_0_syn1lfpjv((*fo_0).wbuf_0, IL64(0));
      NI64 X60Qx_4 = len_3_Irwqcn4_syn1lfpjv((*fo_0).wbuf_0);
      NB8 X60Qx_5 = rawWriteAll_0_syn1lfpjv((*fo_0).fd_0, ((void*)(&(*X60Qx_3))), X60Qx_4);
      if ((!X60Qx_5)){
        {
          NU8* X60Qdesugar_0 = (&(*fo_0).flags_0);
          FileFlag_0_syn1lfpjv X60Qdesugar_1 = IL64(3);
          (*X60Qdesugar_0) = ((NU8)((*X60Qdesugar_0) | ((NU8)(((NU8)IL64(1)) << ((NU)(X60Qdesugar_1 & IL64(7)))))));}}
      setLen_0_Ifg83xa1_syn1lfpjv((&(*fo_0).wbuf_0), IL64(0));}}}
N_NIMCALL(void, flushStdStreams_0_syn1lfpjv)(void){
  {
    X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv* fX60Qh_198 = stdout_0_syn1lfpjv;
    {
      flushImpl_0_syn1lfpjv((&(*fX60Qh_198).d_00));
      returnLabelX60Qh_199: ;}}
  {
    X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv* fX60Qh_200 = stderr_0_syn1lfpjv;
    {
      flushImpl_0_syn1lfpjv((&(*fX60Qh_200).d_00));
      returnLabelX60Qh_201: ;}}}
void write_2_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv* f_8, NI64 x_0){
  string_0_sysvq0asl X60Qx_23 = dollarQ_1_sysvq0asl(x_0);
  {
    string_0_sysvq0asl sX60Qh_315 = X60Qx_23;
    {
      NC8* X60QxX60Qh_316 = readRawData_0_sysvq0asl((&sX60Qh_315), IL64(0));
      NI64 X60QxX60Qh_317 = len_4_sysvq0asl(sX60Qh_315);
      {
        void* pX60Qh_320 = ((void*)X60QxX60Qh_316);
        {
          {
            FileObj_0_syn1lfpjv* foX60Qh_323 = (&(*f_8).d_00);
            {
              if (X60QxX60Qh_317 <= IL64(0)){
                {
                  goto returnLabelX60Qh_336;}}
              NI64 oldLenX60Qh_326;
              {
                seq_0_I7epg22_syn1lfpjv sX60Qh_337 = (*foX60Qh_323).wbuf_0;
                {
                  oldLenX60Qh_326 = sX60Qh_337.len_0;
                  returnLabelX60Qh_339: ;}}
              {
                seq_0_I7epg22_syn1lfpjv* sX60Qh_340 = (&(*foX60Qh_323).wbuf_0);
                NI64 newLenX60Qh_341 = ((NI64)(oldLenX60Qh_326 + X60QxX60Qh_317));
                {
                  if (newLenX60Qh_341 < (*sX60Qh_340).len_0){
                    {
                      shrink_0_Ib39p9b1_syn1lfpjv(sX60Qh_340, newLenX60Qh_341);}}
                  else {
                    {
                      NB8 fencedX60Qh_342 = seqFenceEnter_0_Iy92phs1_syn1lfpjv();
                      NI64 iX60Qh_343 = (*sX60Qh_340).len_0;
                      growUnsafeImpl_0_Iow8wmb1_syn1lfpjv(sX60Qh_340, newLenX60Qh_341);
                      if (newLenX60Qh_341 <= (*sX60Qh_340).len_0){
                        {
                          while (NIM_TRUE){
                            {
                              if (iX60Qh_343 < newLenX60Qh_341){
                                {
                                  (*sX60Qh_340).data_0[iX60Qh_343] = (NC8)'\000';
                                  iX60Qh_343 = ((NI64)(iX60Qh_343 + IL64(1)));}}
                              else {
                                {
                                  goto XC2QXB4QlxX60Qh_344;}}}}
                          XC2QXB4QlxX60Qh_344: ;}}
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_342);}}
                  returnLabelX60Qh_345: ;}}
              NI64 X60QxX60Qh_327;
              {
                seq_0_I7epg22_syn1lfpjv sX60Qh_346 = (*foX60Qh_323).wbuf_0;
                {
                  X60QxX60Qh_327 = sX60Qh_346.len_0;
                  returnLabelX60Qh_348: ;}}
              if (X60QxX60Qh_327 <= oldLenX60Qh_326){
                {
                  NU8* X60QdesugarX60Qh_328 = (&(*foX60Qh_323).flags_0);
                  FileFlag_0_syn1lfpjv X60QdesugarX60Qh_329 = IL64(3);
                  (*X60QdesugarX60Qh_328) = ((NU8)((*X60QdesugarX60Qh_328) | ((NU8)(((NU8)IL64(1)) << ((NU)(X60QdesugarX60Qh_329 & IL64(7)))))));
                  goto returnLabelX60Qh_336;}}
              NC8* X60QxX60Qh_330;
              {
                seq_0_I7epg22_syn1lfpjv sX60QbX60Qh_349 = (*foX60Qh_323).wbuf_0;
                {
                  X60QxX60Qh_330 = (&sX60QbX60Qh_349.data_0[oldLenX60Qh_326]);
                  returnLabelX60Qh_352: ;}}
              copyMem_0_sysvq0asl(((void*)(&(*X60QxX60Qh_330))), pX60Qh_320, X60QxX60Qh_317);
              {
                NU8 X60QdesugarX60Qh_331 = (*foX60Qh_323).flags_0;
                NU64 X60QdesugarX60Qh_332 = ((NU)IL64(4));
                if (((NU8)(X60QdesugarX60Qh_331 & ((NU8)(((NU8)IL64(1)) << ((NU)(X60QdesugarX60Qh_332 & 7ull)))))) != 0ull){
                  {
                    goto X60QLX60Qh_334;}}
                {
                  NI64 X60QxX60Qh_333;
                  {
                    seq_0_I7epg22_syn1lfpjv sX60Qh_353 = (*foX60Qh_323).wbuf_0;
                    {
                      X60QxX60Qh_333 = sX60Qh_353.len_0;
                      returnLabelX60Qh_355: ;}}
                  if ((!(((NI64)IL64(8192)) <= X60QxX60Qh_333))){
                    {
                      goto X60QLX60Qh_335;}}}
                X60QLX60Qh_334: ;
                flushImpl_0_syn1lfpjv(foX60Qh_323);}
              X60QLX60Qh_335: ;
              returnLabelX60Qh_336: ;}}
          returnLabelX60Qh_322: ;}}
      returnLabelX60Qh_318: ;}}
  nimStrDestroy(X60Qx_23);}
void write_7_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv* f_13, NC8 c_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NC8 ch_0 = c_0;
  {
    void* pX60Qh_453 = ((void*)(&ch_0));
    {
      {
        FileObj_0_syn1lfpjv* foX60Qh_456 = (&(*f_13).d_00);
        {
          if (IL64(1) <= IL64(0)){
            {
              goto returnLabelX60Qh_469;}}
          NI64 oldLenX60Qh_459;
          {
            seq_0_I7epg22_syn1lfpjv sX60Qh_470 = (*foX60Qh_456).wbuf_0;
            {
              oldLenX60Qh_459 = sX60Qh_470.len_0;
              returnLabelX60Qh_472: ;}}
          {
            seq_0_I7epg22_syn1lfpjv* sX60Qh_473 = (&(*foX60Qh_456).wbuf_0);
            NI64 newLenX60Qh_474 = ((NI64)(oldLenX60Qh_459 + IL64(1)));
            {
              if (newLenX60Qh_474 < (*sX60Qh_473).len_0){
                {
                  {
                    {
                      NB8 fencedX60Qh_481 = seqFenceEnter_0_Iy92phs1_syn1lfpjv();
                      NI64 iX60Qh_482 = ((NI64)((*sX60Qh_473).len_0 - IL64(1)));
                      while (NIM_TRUE){
                        {
                          if (newLenX60Qh_474 <= iX60Qh_482){
                            {
                              iX60Qh_482 = ((NI64)(iX60Qh_482 - IL64(1)));}}
                          else {
                            {
                              goto XC2QXB4QlxX60Qh_483;}}}}
                      XC2QXB4QlxX60Qh_483: ;
                      (*sX60Qh_473).len_0 = newLenX60Qh_474;
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_481);
                      returnLabelX60Qh_484: ;}}}}
              else {
                {
                  NB8 fencedX60Qh_475;
                  {
                    {
                      fencedX60Qh_475 = NIM_FALSE;
                      returnLabelX60Qh_486: ;}}
                  NI64 iX60Qh_476 = (*sX60Qh_473).len_0;
                  {
                    {
                      NI64 X60QconstRefTempX60Qh_489;
                      LENGC_OVF_ = __builtin_smulll_overflow(newLenX60Qh_474, sizeof(NC8), (long long int*)(&X60QconstRefTempX60Qh_489));
                      NI64 newSizeX60Qh_490 = X60QconstRefTempX60Qh_489;
                      if (LENGC_OVF_){
                        goto XC2QXB4QctX60Qh_492;}
                      XC2QXB4QczX60Qh_491: ;
                      if ((!(((NI64)IL64(4611686018427387903)) < newLenX60Qh_474))){
                        goto XC2QXB4QceX60Qh_493;}
                      XC2QXB4QctX60Qh_492: ;
                      {
                        oomHandler_0_sysvq0asl(((NI64)IL64(9223372036854775807)));
                        goto returnLabelX60Qh_496;}
                      XC2QXB4QceX60Qh_493: ;
                      NI64 X60QxX60Qh_494 = capInBytes_0_Isccluk1_syn1lfpjv((*sX60Qh_473));
                      if (X60QxX60Qh_494 < newSizeX60Qh_490){
                        {
                          NB8 X60QxX60Qh_495 = resize_0_Irimnxi1_syn1lfpjv(sX60Qh_473, ((NI64)(newLenX60Qh_474 - (*sX60Qh_473).len_0)));
                          if ((!X60QxX60Qh_495)){
                            {
                              goto returnLabelX60Qh_496;}}}}
                      (*sX60Qh_473).len_0 = newLenX60Qh_474;
                      returnLabelX60Qh_496: ;}}
                  if (newLenX60Qh_474 <= (*sX60Qh_473).len_0){
                    {
                      while (NIM_TRUE){
                        {
                          if (iX60Qh_476 < newLenX60Qh_474){
                            {
                              (*sX60Qh_473).data_0[iX60Qh_476] = (NC8)'\000';
                              iX60Qh_476 = ((NI64)(iX60Qh_476 + IL64(1)));}}
                          else {
                            {
                              goto XC2QXB4QlxX60Qh_477;}}}}
                      XC2QXB4QlxX60Qh_477: ;}}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_475);}}
              returnLabelX60Qh_478: ;}}
          NI64 X60QxX60Qh_460;
          {
            seq_0_I7epg22_syn1lfpjv sX60Qh_497 = (*foX60Qh_456).wbuf_0;
            {
              X60QxX60Qh_460 = sX60Qh_497.len_0;
              returnLabelX60Qh_499: ;}}
          if (X60QxX60Qh_460 <= oldLenX60Qh_459){
            {
              NU8* X60QdesugarX60Qh_461 = (&(*foX60Qh_456).flags_0);
              FileFlag_0_syn1lfpjv X60QdesugarX60Qh_462 = IL64(3);
              (*X60QdesugarX60Qh_461) = ((NU8)((*X60QdesugarX60Qh_461) | ((NU8)(((NU8)IL64(1)) << ((NU)(X60QdesugarX60Qh_462 & IL64(7)))))));
              goto returnLabelX60Qh_469;}}
          NC8* X60QxX60Qh_463;
          {
            seq_0_I7epg22_syn1lfpjv sX60QbX60Qh_500 = (*foX60Qh_456).wbuf_0;
            {
              X60QxX60Qh_463 = (&sX60QbX60Qh_500.data_0[oldLenX60Qh_459]);
              returnLabelX60Qh_503: ;}}
          copyMem_0_sysvq0asl(((void*)(&(*X60QxX60Qh_463))), pX60Qh_453, IL64(1));
          {
            NU8 X60QdesugarX60Qh_464 = (*foX60Qh_456).flags_0;
            NU64 X60QdesugarX60Qh_465 = ((NU)IL64(4));
            if (((NU8)(X60QdesugarX60Qh_464 & ((NU8)(((NU8)IL64(1)) << ((NU)(X60QdesugarX60Qh_465 & 7ull)))))) != 0ull){
              {
                goto X60QLX60Qh_467;}}
            {
              NI64 X60QxX60Qh_466;
              {
                seq_0_I7epg22_syn1lfpjv sX60Qh_504 = (*foX60Qh_456).wbuf_0;
                {
                  X60QxX60Qh_466 = sX60Qh_504.len_0;
                  returnLabelX60Qh_506: ;}}
              if ((!(((NI64)IL64(8192)) <= X60QxX60Qh_466))){
                {
                  goto X60QLX60Qh_468;}}}
            X60QLX60Qh_467: ;
            flushImpl_0_syn1lfpjv(foX60Qh_456);}
          X60QLX60Qh_468: ;
          returnLabelX60Qh_469: ;}}
      returnLabelX60Qh_455: ;}}}
static inline seq_0_I7epg22_syn1lfpjv newSeqUninit_0_I5ncg7j_syn1lfpjv(NI64 size_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I7epg22_syn1lfpjv result_28;
  if (size_4 == IL64(0)){
    {
      result_28 = (seq_0_I7epg22_syn1lfpjv){
        .len_0 = size_4, .data_0 = NIM_NIL}
      ;}}
  else {
    {
      NI64 memSize_0;
      {
        {
          NI64 X60QconstRefTempX60Qh_1581;
          LENGC_OVF_ = __builtin_smulll_overflow(size_4, sizeof(NC8), (long long int*)(&X60QconstRefTempX60Qh_1581));
          memSize_0 = X60QconstRefTempX60Qh_1581;
          if (LENGC_OVF_){
            goto XC2QXB4QctX60Qh_1583;}
          XC2QXB4QczX60Qh_1582: ;
          if ((!(((NI64)IL64(4611686018427387903)) < size_4))){
            goto XC2QXB4QceX60Qh_1584;}
          XC2QXB4QctX60Qh_1583: ;
          {
            memSize_0 = ((NI64)IL64(9223372036854775807));}
          XC2QXB4QceX60Qh_1584: ;
          returnLabelX60Qh_1585: ;}}
      void* X60Qx_61 = alloc_1_sysvq0asl(memSize_0);
      result_28 = (seq_0_I7epg22_syn1lfpjv){
        .len_0 = size_4, .data_0 = ((NC8*)X60Qx_61)}
      ;
      if ((!(result_28.data_0 == NIM_NIL))){
        {
          string_0_sysvq0asl X60Qx_62 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_syn1lfpjv)}
          ;}}
      else {
        {
          result_28.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSize_0);}}}}
  return result_28;}
static inline NI64 len_3_Irwqcn4_syn1lfpjv(seq_0_I7epg22_syn1lfpjv s_8){
  NI64 result_30;
  result_30 = s_8.len_0;
  return result_30;}
static inline NC8* getQ_8_I4buju61X60Qbody_0_syn1lfpjv(seq_0_I7epg22_syn1lfpjv sX60Qb_9, NI64 iX60Qb_1){
  NC8* result_32;
  result_32 = (&sX60Qb_9.data_0[iX60Qb_1]);
  return result_32;}
void setLen_0_Ifg83xa1_syn1lfpjv(seq_0_I7epg22_syn1lfpjv* s_10, NI64 newLen_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  if (newLen_1 < (*s_10).len_0){
    {
      {
        {
          NB8 fencedX60Qh_1592;
          {
            {
              fencedX60Qh_1592 = NIM_FALSE;
              returnLabelX60Qh_1597: ;}}
          NI64 iX60Qh_1593 = ((NI64)((*s_10).len_0 - IL64(1)));
          while (NIM_TRUE){
            {
              if (newLen_1 <= iX60Qh_1593){
                {
                  iX60Qh_1593 = ((NI64)(iX60Qh_1593 - IL64(1)));}}
              else {
                {
                  goto XC2QXB4QlxX60Qh_1594;}}}}
          XC2QXB4QlxX60Qh_1594: ;
          (*s_10).len_0 = newLen_1;
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1592);
          returnLabelX60Qh_1595: ;}}}}
  else {
    {
      NB8 fenced_0;
      {
        {
          fenced_0 = NIM_FALSE;
          returnLabelX60Qh_1599: ;}}
      NI64 i_2 = (*s_10).len_0;
      {
        {
          NI64 X60QconstRefTempX60Qh_1602;
          LENGC_OVF_ = __builtin_smulll_overflow(newLen_1, sizeof(NC8), (long long int*)(&X60QconstRefTempX60Qh_1602));
          NI64 newSizeX60Qh_1603 = X60QconstRefTempX60Qh_1602;
          if (LENGC_OVF_){
            goto XC2QXB4QctX60Qh_1605;}
          XC2QXB4QczX60Qh_1604: ;
          if ((!(((NI64)IL64(4611686018427387903)) < newLen_1))){
            goto XC2QXB4QceX60Qh_1606;}
          XC2QXB4QctX60Qh_1605: ;
          {
            oomHandler_0_sysvq0asl(((NI64)IL64(9223372036854775807)));
            goto returnLabelX60Qh_1609;}
          XC2QXB4QceX60Qh_1606: ;
          NI64 X60QxX60Qh_1607;
          {
            {
              if ((!((*s_10).data_0 == NIM_NIL))){
                {
                  NI64 X60QxX60Qh_1613 = allocatedSize_0_sysvq0asl(((void*)((void*)(*s_10).data_0)));
                  X60QxX60Qh_1607 = X60QxX60Qh_1613;}}
              else {
                {
                  X60QxX60Qh_1607 = IL64(0);}}
              returnLabelX60Qh_1614: ;}}
          if (X60QxX60Qh_1607 < newSizeX60Qh_1603){
            {
              NB8 X60QxX60Qh_1608;
              {
                NI64 addedElementsX60Qh_1616 = ((NI64)(newLen_1 - (*s_10).len_0));
                {
                  NI64 X60QxX60Qh_1618;
                  {
                    {
                      if ((!((*s_10).data_0 == NIM_NIL))){
                        {
                          NI64 X60QxX60Qh_1628 = allocatedSize_0_sysvq0asl(((void*)((void*)(*s_10).data_0)));
                          X60QxX60Qh_1618 = X60QxX60Qh_1628;}}
                      else {
                        {
                          X60QxX60Qh_1618 = IL64(0);}}
                      returnLabelX60Qh_1629: ;}}
                  NI64 oldCapX60Qh_1619 = ((NI64)(X60QxX60Qh_1618 / sizeof(NC8)));
                  NI64 newCapX60Qh_1620 = recalcCap_0_sysvq0asl(oldCapX60Qh_1619, addedElementsX60Qh_1616);
                  NI64 memSizeX60Qh_1621;
                  {
                    {
                      NI64 X60QconstRefTempX60Qh_1632;
                      LENGC_OVF_ = __builtin_smulll_overflow(newCapX60Qh_1620, sizeof(NC8), (long long int*)(&X60QconstRefTempX60Qh_1632));
                      memSizeX60Qh_1621 = X60QconstRefTempX60Qh_1632;
                      if (LENGC_OVF_){
                        goto XC2QXB4QctX60Qh_1634;}
                      XC2QXB4QczX60Qh_1633: ;
                      if ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1620))){
                        goto XC2QXB4QceX60Qh_1635;}
                      XC2QXB4QctX60Qh_1634: ;
                      {
                        memSizeX60Qh_1621 = ((NI64)IL64(9223372036854775807));}
                      XC2QXB4QceX60Qh_1635: ;
                      returnLabelX60Qh_1636: ;}}
                  void* X60QxX60Qh_1622 = realloc_1_sysvq0asl(((void*)((void*)(*s_10).data_0)), memSizeX60Qh_1621);
                  NC8* pX60Qh_1623 = ((NC8*)X60QxX60Qh_1622);
                  if (pX60Qh_1623 == NIM_NIL){
                    {
                      oomHandler_0_sysvq0asl(memSizeX60Qh_1621);
                      X60QxX60Qh_1608 = NIM_FALSE;}}
                  else {
                    {
                      (*s_10).data_0 = pX60Qh_1623;
                      X60QxX60Qh_1608 = NIM_TRUE;}}
                  returnLabelX60Qh_1624: ;}}
              if ((!X60QxX60Qh_1608)){
                {
                  goto returnLabelX60Qh_1609;}}}}
          (*s_10).len_0 = newLen_1;
          returnLabelX60Qh_1609: ;}}
      if (newLen_1 <= (*s_10).len_0){
        {
          while (NIM_TRUE){
            {
              if (i_2 < newLen_1){
                {
                  (*s_10).data_0[i_2] = (NC8)'\000';
                  i_2 = ((NI64)(i_2 + IL64(1)));}}
              else {
                {
                  goto XC2QXB4Qlx_1;}}}}
          XC2QXB4Qlx_1: ;}}
      seqFenceExit_0_sysvq0asl(fenced_0);}}}
void shrink_0_Ib39p9b1_syn1lfpjv(seq_0_I7epg22_syn1lfpjv* s_13, NI64 newLen_4){
  NB8 fenced_1;
  {
    {
      fenced_1 = NIM_FALSE;
      returnLabelX60Qh_1642: ;}}
  NI64 i_3 = ((NI64)((*s_13).len_0 - IL64(1)));
  while (NIM_TRUE){
    {
      if (newLen_4 <= i_3){
        {
          i_3 = ((NI64)(i_3 - IL64(1)));}}
      else {
        {
          goto XC2QXB4Qlx_1;}}}}
  XC2QXB4Qlx_1: ;
  (*s_13).len_0 = newLen_4;
  seqFenceExit_0_sysvq0asl(fenced_1);}
static inline NB8 seqFenceEnter_0_Iy92phs1_syn1lfpjv(void){
  NB8 result_38;
  result_38 = NIM_FALSE;
  return result_38;}
void growUnsafeImpl_0_Iow8wmb1_syn1lfpjv(seq_0_I7epg22_syn1lfpjv* s_14, NI64 newLen_5){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_smulll_overflow(newLen_5, sizeof(NC8), (long long int*)(&X60QconstRefTemp_0));
  NI64 newSize_0 = X60QconstRefTemp_0;
  if (LENGC_OVF_){
    goto XC2QXB4Qct_1;}
  XC2QXB4Qcz_3: ;
  if ((!(((NI64)IL64(4611686018427387903)) < newLen_5))){
    goto XC2QXB4Qce_2;}
  XC2QXB4Qct_1: ;
  {
    oomHandler_0_sysvq0asl(((NI64)IL64(9223372036854775807)));
    return;}
  XC2QXB4Qce_2: ;
  NI64 X60Qx_63;
  {
    {
      if ((!((*s_14).data_0 == NIM_NIL))){
        {
          NI64 X60QxX60Qh_1646 = allocatedSize_0_sysvq0asl(((void*)((void*)(*s_14).data_0)));
          X60Qx_63 = X60QxX60Qh_1646;}}
      else {
        {
          X60Qx_63 = IL64(0);}}
      returnLabelX60Qh_1647: ;}}
  if (X60Qx_63 < newSize_0){
    {
      NB8 X60Qx_64;
      {
        NI64 addedElementsX60Qh_1649 = ((NI64)(newLen_5 - (*s_14).len_0));
        {
          NI64 X60QxX60Qh_1651;
          {
            {
              if ((!((*s_14).data_0 == NIM_NIL))){
                {
                  NI64 X60QxX60Qh_1661 = allocatedSize_0_sysvq0asl(((void*)((void*)(*s_14).data_0)));
                  X60QxX60Qh_1651 = X60QxX60Qh_1661;}}
              else {
                {
                  X60QxX60Qh_1651 = IL64(0);}}
              returnLabelX60Qh_1662: ;}}
          NI64 oldCapX60Qh_1652 = ((NI64)(X60QxX60Qh_1651 / sizeof(NC8)));
          NI64 newCapX60Qh_1653 = recalcCap_0_sysvq0asl(oldCapX60Qh_1652, addedElementsX60Qh_1649);
          NI64 memSizeX60Qh_1654;
          {
            {
              NI64 X60QconstRefTempX60Qh_1665;
              LENGC_OVF_ = __builtin_smulll_overflow(newCapX60Qh_1653, sizeof(NC8), (long long int*)(&X60QconstRefTempX60Qh_1665));
              memSizeX60Qh_1654 = X60QconstRefTempX60Qh_1665;
              if (LENGC_OVF_){
                goto XC2QXB4QctX60Qh_1667;}
              XC2QXB4QczX60Qh_1666: ;
              if ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1653))){
                goto XC2QXB4QceX60Qh_1668;}
              XC2QXB4QctX60Qh_1667: ;
              {
                memSizeX60Qh_1654 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_1668: ;
              returnLabelX60Qh_1669: ;}}
          void* X60QxX60Qh_1655 = realloc_1_sysvq0asl(((void*)((void*)(*s_14).data_0)), memSizeX60Qh_1654);
          NC8* pX60Qh_1656 = ((NC8*)X60QxX60Qh_1655);
          if (pX60Qh_1656 == NIM_NIL){
            {
              oomHandler_0_sysvq0asl(memSizeX60Qh_1654);
              X60Qx_64 = NIM_FALSE;}}
          else {
            {
              (*s_14).data_0 = pX60Qh_1656;
              X60Qx_64 = NIM_TRUE;}}
          returnLabelX60Qh_1657: ;}}
      if ((!X60Qx_64)){
        {
          return;}}}}
  (*s_14).len_0 = newLen_5;}
static inline NI64 capInBytes_0_Isccluk1_syn1lfpjv(seq_0_I7epg22_syn1lfpjv s_16){
  NI64 result_39;
  NI64 X60Qx_65;
  if ((!(s_16.data_0 == NIM_NIL))){
    {
      NI64 X60Qx_66 = allocatedSize_0_sysvq0asl(((void*)((void*)s_16.data_0)));
      X60Qx_65 = X60Qx_66;}}
  else {
    {
      X60Qx_65 = IL64(0);}}
  result_39 = X60Qx_65;
  return result_39;}
NB8 resize_0_Irimnxi1_syn1lfpjv(seq_0_I7epg22_syn1lfpjv* dest_2, NI64 addedElements_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 result_40;
  NI64 X60Qx_67;
  {
    {
      if ((!((*dest_2).data_0 == NIM_NIL))){
        {
          NI64 X60QxX60Qh_1673 = allocatedSize_0_sysvq0asl(((void*)((void*)(*dest_2).data_0)));
          X60Qx_67 = X60QxX60Qh_1673;}}
      else {
        {
          X60Qx_67 = IL64(0);}}
      returnLabelX60Qh_1674: ;}}
  NI64 oldCap_0 = ((NI64)(X60Qx_67 / sizeof(NC8)));
  NI64 newCap_0 = recalcCap_0_sysvq0asl(oldCap_0, addedElements_1);
  NI64 memSize_1;
  {
    {
      NI64 X60QconstRefTempX60Qh_1677;
      LENGC_OVF_ = __builtin_smulll_overflow(newCap_0, sizeof(NC8), (long long int*)(&X60QconstRefTempX60Qh_1677));
      memSize_1 = X60QconstRefTempX60Qh_1677;
      if (LENGC_OVF_){
        goto XC2QXB4QctX60Qh_1679;}
      XC2QXB4QczX60Qh_1678: ;
      if ((!(((NI64)IL64(4611686018427387903)) < newCap_0))){
        goto XC2QXB4QceX60Qh_1680;}
      XC2QXB4QctX60Qh_1679: ;
      {
        memSize_1 = ((NI64)IL64(9223372036854775807));}
      XC2QXB4QceX60Qh_1680: ;
      returnLabelX60Qh_1681: ;}}
  void* X60Qx_68 = realloc_1_sysvq0asl(((void*)((void*)(*dest_2).data_0)), memSize_1);
  NC8* p_4 = ((NC8*)X60Qx_68);
  if (p_4 == NIM_NIL){
    {
      oomHandler_0_sysvq0asl(memSize_1);
      result_40 = NIM_FALSE;}}
  else {
    {
      (*dest_2).data_0 = p_4;
      result_40 = NIM_TRUE;}}
  return result_40;}
void X60Qini_0_syn1lfpjv(void){
  if (X60QiniGuard_0_syn1lfpjv){
    return;}
  X60QiniGuard_0_syn1lfpjv = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_for2ybv4p1();
  X60Qini_0_comwsgwbr1();
  {
    int fdX60Qh_1835 = ((int)IL64(0));
    NU8 flagsX60Qh_1836 = ((NU8)1ull);
    {
      X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv* resultX60Qh_1837;
      {
        {
          (*(&resultX60Qh_1837)) = NIM_NIL;
          returnLabelX60Qh_1846: ;}}
      seq_0_I7epg22_syn1lfpjv X60QxX60Qh_1838;
      {
        {
          {
            X60QxX60Qh_1838 = (seq_0_I7epg22_syn1lfpjv){
              .len_0 = IL64(0), .data_0 = NIM_NIL}
            ;}
          returnLabelX60Qh_1852: ;}}
      seq_0_I7epg22_syn1lfpjv X60QxX60Qh_1839;
      {
        {
          {
            X60QxX60Qh_1839 = (seq_0_I7epg22_syn1lfpjv){
              .len_0 = IL64(0), .data_0 = NIM_NIL}
            ;}
          returnLabelX60Qh_1865: ;}}
      seq_0_I7epg22_syn1lfpjv X60QtmpX60Qh_1840 = X60QxX60Qh_1838;
      seq_0_I7epg22_syn1lfpjv X60QtmpX60Qh_1841 = X60QxX60Qh_1839;
      void* X60QxcX60Qh_1842 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv));
      X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv* X60QtmpX60Qh_1843 = ((X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv*)X60QxcX60Qh_1842);
      if ((!(X60QtmpX60Qh_1843 == NIM_NIL))){
        (*X60QtmpX60Qh_1843) = (X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv){
          .r_00 = IL64(0), .d_00 = (FileObj_0_syn1lfpjv){
            .fd_0 = fdX60Qh_1835, .flags_0 = flagsX60Qh_1836, .wbuf_0 = X60QtmpX60Qh_1840, .rbuf_0 = X60QtmpX60Qh_1841, .rpos_0 = ((NI64)IL64(0))}}
        ;}
      resultX60Qh_1837 = X60QtmpX60Qh_1843;
      stdin_0_syn1lfpjv = resultX60Qh_1837;
      returnLabelX60Qh_1844: ;}}
  {
    int fdX60Qh_1873 = ((int)IL64(1));
    NU8 flagsX60Qh_1874 = ((NU8)2ull);
    {
      X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv* resultX60Qh_1875;
      {
        {
          (*(&resultX60Qh_1875)) = NIM_NIL;
          returnLabelX60Qh_1884: ;}}
      seq_0_I7epg22_syn1lfpjv X60QxX60Qh_1876;
      {
        {
          {
            X60QxX60Qh_1876 = (seq_0_I7epg22_syn1lfpjv){
              .len_0 = IL64(0), .data_0 = NIM_NIL}
            ;}
          returnLabelX60Qh_1890: ;}}
      seq_0_I7epg22_syn1lfpjv X60QxX60Qh_1877;
      {
        {
          {
            X60QxX60Qh_1877 = (seq_0_I7epg22_syn1lfpjv){
              .len_0 = IL64(0), .data_0 = NIM_NIL}
            ;}
          returnLabelX60Qh_1903: ;}}
      seq_0_I7epg22_syn1lfpjv X60QtmpX60Qh_1878 = X60QxX60Qh_1876;
      seq_0_I7epg22_syn1lfpjv X60QtmpX60Qh_1879 = X60QxX60Qh_1877;
      void* X60QxcX60Qh_1880 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv));
      X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv* X60QtmpX60Qh_1881 = ((X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv*)X60QxcX60Qh_1880);
      if ((!(X60QtmpX60Qh_1881 == NIM_NIL))){
        (*X60QtmpX60Qh_1881) = (X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv){
          .r_00 = IL64(0), .d_00 = (FileObj_0_syn1lfpjv){
            .fd_0 = fdX60Qh_1873, .flags_0 = flagsX60Qh_1874, .wbuf_0 = X60QtmpX60Qh_1878, .rbuf_0 = X60QtmpX60Qh_1879, .rpos_0 = ((NI64)IL64(0))}}
        ;}
      resultX60Qh_1875 = X60QtmpX60Qh_1881;
      stdout_0_syn1lfpjv = resultX60Qh_1875;
      returnLabelX60Qh_1882: ;}}
  {
    int fdX60Qh_1911 = ((int)IL64(2));
    NU8 flagsX60Qh_1912 = ((NU8)18ull);
    {
      X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv* resultX60Qh_1913;
      {
        {
          (*(&resultX60Qh_1913)) = NIM_NIL;
          returnLabelX60Qh_1922: ;}}
      seq_0_I7epg22_syn1lfpjv X60QxX60Qh_1914 = newSeqUninit_0_I5ncg7j_syn1lfpjv(IL64(0));
      seq_0_I7epg22_syn1lfpjv X60QxX60Qh_1915 = newSeqUninit_0_I5ncg7j_syn1lfpjv(IL64(0));
      seq_0_I7epg22_syn1lfpjv X60QtmpX60Qh_1916 = X60QxX60Qh_1914;
      seq_0_I7epg22_syn1lfpjv X60QtmpX60Qh_1917 = X60QxX60Qh_1915;
      void* X60QxcX60Qh_1918 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv));
      X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv* X60QtmpX60Qh_1919 = ((X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv*)X60QxcX60Qh_1918);
      if ((!(X60QtmpX60Qh_1919 == NIM_NIL))){
        (*X60QtmpX60Qh_1919) = (X60Qt_0_IArefSX46ileX4fbj0syn1lfpjv_syn1lfpjv){
          .r_00 = IL64(0), .d_00 = (FileObj_0_syn1lfpjv){
            .fd_0 = fdX60Qh_1911, .flags_0 = flagsX60Qh_1912, .wbuf_0 = X60QtmpX60Qh_1916, .rbuf_0 = X60QtmpX60Qh_1917, .rpos_0 = ((NI64)IL64(0))}}
        ;}
      resultX60Qh_1913 = X60QtmpX60Qh_1919;
      stderr_0_syn1lfpjv = resultX60Qh_1913;
      returnLabelX60Qh_1920: ;}}
  setExitFlush_0_sysvq0asl(flushStdStreams_0_syn1lfpjv);}
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
static inline void copyMem_0_sysvq0asl(void* dest_4, void* src_3, NI64 size_3){
  memcpy(dest_4, src_3, ((size_t)size_3));}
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
static inline void setExitFlush_0_sysvq0asl(X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl p_0){
  gExitFlush_0_sysvq0asl = p_0;}
