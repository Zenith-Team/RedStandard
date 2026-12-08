/*===---- ppc_ghs.h - PowerPC GHS Compatibility Intrinsics ----===*/

#ifndef _PPC_GHS_H
#define _PPC_GHS_H

#define __GHS_INLINE                                                           \
  static __inline__ __attribute__((__always_inline__, __nodebug__))
#define __GHS_INLINE_CONST                                                     \
  static __inline__ __attribute__((__always_inline__, __nodebug__, __const__))

/* Interrupts and Machine State Register (MSR) */

__GHS_INLINE void __DI(void) {
  unsigned int __msr;
  __asm__ volatile("mfmsr %0\n\t"
                   "rlwinm %0, %0, 0, 17, 15\n\t"
                   "mtmsr %0"
                   : "=r"(__msr)
                   :
                   : "memory");
}

__GHS_INLINE void __EI(void) {
  unsigned int __msr;
  __asm__ volatile("mfmsr %0\n\t"
                   "ori %0, %0, 0x8000\n\t"
                   "mtmsr %0"
                   : "=r"(__msr)
                   :
                   : "memory");
}

__GHS_INLINE unsigned int __DIR(void) {
  unsigned int __old, __tmp;
  __asm__ volatile("mfmsr %0\n\t"
                   "rlwinm %1, %0, 0, 17, 15\n\t"
                   "mtmsr %1"
                   : "=&r"(__old), "=&r"(__tmp)
                   :
                   : "memory");
  return __old;
}

__GHS_INLINE unsigned int __EIR(void) {
  unsigned int __old, __tmp;
  __asm__ volatile("mfmsr %0\n\t"
                   "ori %1, %0, 0x8000\n\t"
                   "mtmsr %1"
                   : "=&r"(__old), "=&r"(__tmp)
                   :
                   : "memory");
  return __old;
}

__GHS_INLINE void __RIR(unsigned int __key) {
  unsigned int __msr;
  __asm__ volatile("mfmsr %0\n\t"
                   "rlwimi %0, %1, 0, 16, 16\n\t"
                   "mtmsr %0"
                   : "=&r"(__msr)
                   : "r"(__key)
                   : "memory");
}

__GHS_INLINE unsigned int __GETSR(void) {
  unsigned int __msr;
  __asm__ volatile("mfmsr %0" : "=r"(__msr));
  return __msr;
}

__GHS_INLINE void __SETSR(unsigned int __val) {
  __asm__ volatile("mtmsr %0" : : "r"(__val) : "memory");
}

__GHS_INLINE void __PUTSR(unsigned int __val) { __SETSR(__val); }

/* GPR, SPR, DCR, and Time Base Registers */

#define __GETREG(__reg)                                                        \
  __extension__({                                                              \
    unsigned int __ppc_ghs_val;                                                \
    __asm__ volatile("mr %0, %1" : "=r"(__ppc_ghs_val) : "i"(__reg));          \
    __ppc_ghs_val;                                                             \
  })

#define __SETREG(__reg, __val)                                                 \
  do {                                                                         \
    __asm__ volatile("mr %0, %1"                                               \
                     :                                                         \
                     : "i"(__reg), "r"((unsigned int)(__val)));                \
  } while (0)

#ifndef __MTSPR
#define __MTSPR(__spr, __val)                                                  \
  __builtin_ppc_mtspr((__spr), (unsigned long)(__val))
#endif

#ifndef __MFSPR
#define __MFSPR(__spr) ((unsigned int)__builtin_ppc_mfspr((__spr)))
#endif

/* Non-volatile mfspr variant: allows CSE/hoisting when SPR is invariant. */
#define __MFSPR_const(__spr)                                                   \
  __extension__({                                                              \
    unsigned int __ppc_ghs_val;                                                \
    __asm__("mfspr %0, %1" : "=r"(__ppc_ghs_val) : "i"(__spr));                \
    __ppc_ghs_val;                                                             \
  })

#define __MTDCR(__dcr, __val)                                                  \
  do {                                                                         \
    __asm__ volatile("mtdcr %0, %1"                                            \
                     :                                                         \
                     : "i"(__dcr), "r"((unsigned int)(__val))                  \
                     : "memory");                                              \
  } while (0)

#define __MFDCR(__dcr)                                                         \
  __extension__({                                                              \
    unsigned int __ppc_ghs_val;                                                \
    __asm__ volatile("mfdcr %0, %1" : "=r"(__ppc_ghs_val) : "i"(__dcr));       \
    __ppc_ghs_val;                                                             \
  })

__GHS_INLINE unsigned int __MFTB(void) {
  unsigned int __val;
  __asm__ volatile("mftb %0" : "=r"(__val));
  return __val;
}

__GHS_INLINE unsigned int __MFTBU(void) {
  unsigned int __val;
  __asm__ volatile("mftbu %0" : "=r"(__val));
  return __val;
}

/* Return Address */

__GHS_INLINE void __builtin_set_return_address(unsigned int __level,
                                               void *__addr) {
  (void)__level;
  void **__caller_sp = *(void ***)__builtin_frame_address(0);
  ((void *volatile *)__caller_sp)[1] = __addr;
  __asm__ volatile("" : : : "lr", "memory");
}

/* Synchronization Instructions */

__GHS_INLINE void __EIEIO(void) { __asm__ volatile("eieio" : : : "memory"); }
__GHS_INLINE void __SYNC(void) { __builtin_ppc_sync(); }
__GHS_INLINE void __ISYNC(void) { __builtin_ppc_isync(); }
__GHS_INLINE void __LWSYNC(void) { __builtin_ppc_lwsync(); }
__GHS_INLINE void __PTESYNC(void) {
  __asm__ volatile("ptesync" : : : "memory");
}
__GHS_INLINE void __TLBSYNC(void) {
  __asm__ volatile("tlbsync" : : : "memory");
}
__GHS_INLINE void __WAIT(void) { __asm__ volatile("wait" : : : "memory"); }

#define __eieio __EIEIO
#define __sync __SYNC
#define __isync __ISYNC
#define __MBAR __EIEIO
#define __MSYNC __SYNC

/* Atomic Load-Reserve / Store-Conditional */

__GHS_INLINE unsigned int __LWARX(volatile void *__p, unsigned int __i) {
  return (unsigned int)__builtin_ppc_lwarx(
      (volatile int *)((volatile char *)__p + __i));
}

__GHS_INLINE unsigned int __STWCX(volatile void *__p, unsigned int __i,
                                  unsigned int __v) {
  return (unsigned int)__builtin_ppc_stwcx(
      (volatile int *)((volatile char *)__p + __i), (int)__v);
}

/* High-Word Integer Multiply and Count Leading Zeros */

__GHS_INLINE_CONST unsigned int __MULUH(unsigned int __a, unsigned int __b) {
  return __builtin_ppc_mulhwu(__a, __b);
}

__GHS_INLINE_CONST signed int __MULSH(signed int __a, signed int __b) {
  return __builtin_ppc_mulhw(__a, __b);
}

#define __mulhwu __MULUH
#define __mulhw __MULSH

__GHS_INLINE_CONST unsigned int __CLZ32(unsigned int __a) {
  return (unsigned int)__builtin_clzg(__a, 32);
}

__GHS_INLINE_CONST unsigned int __CLZ64(unsigned long long __a) {
  return (unsigned int)__builtin_clzg(__a, 64);
}

#define __cntlzw __CLZ32

/* Absolute Value */

__GHS_INLINE_CONST int __abs(int __x) { return __builtin_abs(__x); }
__GHS_INLINE_CONST long __labs(long __x) { return __builtin_labs(__x); }
__GHS_INLINE_CONST double __fabs(double __x) { return __builtin_fabs(__x); }
__GHS_INLINE_CONST float __fabsf(float __x) { return __builtin_fabsf(__x); }
__GHS_INLINE_CONST double __fnabs(double __x) {
  return __builtin_ppc_fnabs(__x);
}
__GHS_INLINE_CONST float __fnabsf(float __x) {
  return __builtin_ppc_fnabss(__x);
}

/* Byte-Reversed Loads and Stores */

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wcast-qual"
__GHS_INLINE short __ppc_ghs_lhbrx(const void *__p) {
  return (short)__builtin_ppc_load2r((unsigned short *)__p);
}

__GHS_INLINE int __ppc_ghs_lwbrx(const void *__p) {
  return (int)__builtin_ppc_load4r((unsigned int *)__p);
}

__GHS_INLINE void __DCBT(const void *__ra, int __rb) {
  __builtin_ppc_dcbt((char *)__ra + __rb);
}
#pragma clang diagnostic pop

__GHS_INLINE void __ppc_ghs_sthbrx(void *__p, unsigned short __v) {
  __builtin_ppc_store2r((unsigned int)__v, (unsigned short *)__p);
}

__GHS_INLINE void __ppc_ghs_stwbrx(void *__p, unsigned int __v) {
  __builtin_ppc_store4r(__v, (unsigned int *)__p);
}

#define __lhbrx(__p, __v) ((__v) = __ppc_ghs_lhbrx((__p)))
#define __lwbrx(__p, __v) ((__v) = __ppc_ghs_lwbrx((__p)))
#define __sthbrx(__p, __v) __ppc_ghs_sthbrx((__p), (unsigned short)(__v))
#define __stwbrx(__p, __v) __ppc_ghs_stwbrx((__p), (unsigned int)(__v))

/* Data Cache Control */

__GHS_INLINE void __DCBF(const void *__ra, int __rb) {
  __builtin_dcbf((const char *)__ra + __rb);
}

__GHS_INLINE void __DCBST(const void *__ra, int __rb) {
  __builtin_ppc_dcbst((const char *)__ra + __rb);
}

__GHS_INLINE void __DCBZ(void *__ra, int __rb) {
  __builtin_ppc_dcbz((char *)__ra + __rb);
}

#define __dcbf __DCBF
#define __dcbt __DCBT
#define __dcbst __DCBST
#define __dcbz __DCBZ

/* Integer Rotate and Mask */

#define __RLWINM(__rs, __sh, __mb, __me)                                       \
  __extension__({                                                              \
    int __ppc_ghs_res;                                                         \
    __asm__("rlwinm %0, %1, %2, %3, %4"                                        \
            : "=r"(__ppc_ghs_res)                                              \
            : "r"((int)(__rs)), "i"((int)(__sh)), "i"((int)(__mb)),            \
              "i"((int)(__me)));                                               \
    __ppc_ghs_res;                                                             \
  })

#define __RLWNM(__rs, __rb, __mb, __me)                                        \
  __extension__({                                                              \
    int __ppc_ghs_res;                                                         \
    __asm__("rlwnm %0, %1, %2, %3, %4"                                         \
            : "=r"(__ppc_ghs_res)                                              \
            : "r"((int)(__rs)), "r"((int)(__rb)), "i"((int)(__mb)),            \
              "i"((int)(__me)));                                               \
    __ppc_ghs_res;                                                             \
  })

#define __RLWIMI(__ra, __rs, __sh, __mb, __me)                                 \
  __extension__({                                                              \
    int __ppc_ghs_res = (int)(__ra);                                           \
    __asm__("rlwimi %0, %1, %2, %3, %4"                                        \
            : "+r"(__ppc_ghs_res)                                              \
            : "r"((int)(__rs)), "i"((int)(__sh)), "i"((int)(__mb)),            \
              "i"((int)(__me)));                                               \
    __ppc_ghs_res;                                                             \
  })

#define __rlwinm __RLWINM
#define __rlwnm __RLWNM
#define __rlwimi __RLWIMI

/* FPSCR Access */

__GHS_INLINE double __MFFS(void) {
  double __val;
  __asm__ volatile("mffs %0" : "=f"(__val));
  return __val;
}

__GHS_INLINE void __MTFSF(double __frb) {
  __asm__ volatile("mtfsf 255, %0" : : "f"(__frb));
}

#define __mffs __MFFS
#define __mtfsf __MTFSF

__GHS_INLINE double __setflm(double __frb) {
  double __old = __MFFS();
  __MTFSF(__frb);
  return __old;
}

/* Floating-Point Fused Multiply-Add / Subtract */

__GHS_INLINE_CONST double __FMADD(double __fra, double __frc, double __frb) {
  return __builtin_elementwise_fma(__fra, __frc, __frb);
}

__GHS_INLINE_CONST double __FMSUB(double __fra, double __frc, double __frb) {
  return __builtin_ppc_fmsub(__fra, __frc, __frb);
}

__GHS_INLINE_CONST double __FNMADD(double __fra, double __frc, double __frb) {
  return __builtin_ppc_fnmadd(__fra, __frc, __frb);
}

__GHS_INLINE_CONST double __FNMSUB(double __fra, double __frc, double __frb) {
  return __builtin_ppc_fnmsub(__fra, __frc, __frb);
}

__GHS_INLINE_CONST float __FMADDS(float __fra, float __frc, float __frb) {
  return __builtin_elementwise_fma(__fra, __frc, __frb);
}

__GHS_INLINE_CONST float __FMSUBS(float __fra, float __frc, float __frb) {
  return __builtin_ppc_fmsubs(__fra, __frc, __frb);
}

__GHS_INLINE_CONST float __FNMADDS(float __fra, float __frc, float __frb) {
  return __builtin_ppc_fnmadds(__fra, __frc, __frb);
}

__GHS_INLINE_CONST float __FNMSUBS(float __fra, float __frc, float __frb) {
  return __builtin_ppc_fnmsubs(__fra, __frc, __frb);
}

#define __fmadd __FMADD
#define __fmsub __FMSUB
#define __fnmadd __FNMADD
#define __fnmsub __FNMSUB
#define __fmadds __FMADDS
#define __fmsubs __FMSUBS
#define __fnmadds __FNMADDS
#define __fnmsubs __FNMSUBS

/* Floating-Point Select and Reciprocal Estimates */

__GHS_INLINE_CONST double __FSEL(double __fra, double __frc, double __frb) {
  return __builtin_ppc_fsel(__fra, __frc, __frb);
}

__GHS_INLINE_CONST float __FSELF(float __fra, float __frc, float __frb) {
  return __builtin_ppc_fsels(__fra, __frc, __frb);
}

__GHS_INLINE_CONST float __FRES(float __fra) {
  return __builtin_ppc_fres(__fra);
}

__GHS_INLINE_CONST double __FRSQRTE(double __fra) {
  return __builtin_ppc_frsqrte(__fra);
}

__GHS_INLINE_CONST float __FRSQRTEF(float __fra) {
  float __res;
  __asm__("frsqrte %0, %1" : "=f"(__res) : "f"(__fra));
  return __res;
}

#undef __GHS_INLINE
#undef __GHS_INLINE_CONST

#endif /* _PPC_GHS_H */
