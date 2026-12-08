/*===---- ppc_ps.h - PowerPC 750CL / Espresso Paired Single Intrinsics -----===
 *
 * Compatible with Green Hills Software Paired Single Extensions for PPC 750CL.
 *
 *===-----------------------------------------------------------------------===*/

#ifndef _PPC_PS_H
#define _PPC_PS_H

typedef float __vec2x32float__
    __attribute__((__vector_size__(8), __aligned__(4)));
typedef __vec2x32float__ f32x2;

#define __PS_INLINE                                                            \
  static __inline__ __attribute__((__always_inline__, __nodebug__, __const__))

/* Unary paired-single operations */
__PS_INLINE f32x2 __PS_ABS(f32x2 __B) {
  return __builtin_ppc_ps_abs(__B);
}
__PS_INLINE f32x2 __PS_NABS(f32x2 __B) {
  return __builtin_ppc_ps_nabs(__B);
}
__PS_INLINE f32x2 __PS_NEG(f32x2 __B) {
  return __builtin_ppc_ps_neg(__B);
}
__PS_INLINE f32x2 __PS_RES(f32x2 __B) {
  return __builtin_ppc_ps_res(__B);
}
__PS_INLINE f32x2 __PS_RSQRTE(f32x2 __B) {
  return __builtin_ppc_ps_rsqrte(__B);
}

/* Binary paired-single operations */
__PS_INLINE f32x2 __PS_ADD(f32x2 __A, f32x2 __B) {
  return __builtin_ppc_ps_add(__A, __B);
}
__PS_INLINE f32x2 __PS_DIV(f32x2 __A, f32x2 __B) {
  return __builtin_ppc_ps_div(__A, __B);
}
__PS_INLINE f32x2 __PS_MERGE00(f32x2 __A, f32x2 __B) {
  return __builtin_ppc_ps_merge00(__A, __B);
}
__PS_INLINE f32x2 __PS_MERGE01(f32x2 __A, f32x2 __B) {
  return __builtin_ppc_ps_merge01(__A, __B);
}
__PS_INLINE f32x2 __PS_MERGE10(f32x2 __A, f32x2 __B) {
  return __builtin_ppc_ps_merge10(__A, __B);
}
__PS_INLINE f32x2 __PS_MERGE11(f32x2 __A, f32x2 __B) {
  return __builtin_ppc_ps_merge11(__A, __B);
}
__PS_INLINE f32x2 __PS_MUL(f32x2 __A, f32x2 __C) {
  return __builtin_ppc_ps_mul(__A, __C);
}
__PS_INLINE f32x2 __PS_MULS0(f32x2 __A, f32x2 __C) {
  return __builtin_ppc_ps_muls0(__A, __C);
}
__PS_INLINE f32x2 __PS_MULS1(f32x2 __A, f32x2 __C) {
  return __builtin_ppc_ps_muls1(__A, __C);
}
__PS_INLINE f32x2 __PS_SUB(f32x2 __A, f32x2 __B) {
  return __builtin_ppc_ps_sub(__A, __B);
}

/* Ternary paired-single operations */
__PS_INLINE f32x2 __PS_MADD(f32x2 __M1, f32x2 __M2, f32x2 __A) {
  return __builtin_ppc_ps_madd(__M1, __M2, __A);
}
__PS_INLINE f32x2 __PS_MADDS0(f32x2 __M1, f32x2 __M2, f32x2 __A) {
  return __builtin_ppc_ps_madds0(__M1, __M2, __A);
}
__PS_INLINE f32x2 __PS_MADDS1(f32x2 __M1, f32x2 __M2, f32x2 __A) {
  return __builtin_ppc_ps_madds1(__M1, __M2, __A);
}
__PS_INLINE f32x2 __PS_MSUB(f32x2 __M1, f32x2 __M2, f32x2 __S) {
  return __builtin_ppc_ps_msub(__M1, __M2, __S);
}
__PS_INLINE f32x2 __PS_NMADD(f32x2 __M1, f32x2 __M2, f32x2 __A) {
  return __builtin_ppc_ps_nmadd(__M1, __M2, __A);
}
__PS_INLINE f32x2 __PS_NMSUB(f32x2 __M1, f32x2 __M2, f32x2 __S) {
  return __builtin_ppc_ps_nmsub(__M1, __M2, __S);
}
__PS_INLINE f32x2 __PS_SEL(f32x2 __A, f32x2 __C, f32x2 __B) {
  return __builtin_ppc_ps_sel(__A, __C, __B);
}
__PS_INLINE f32x2 __PS_SUM0(f32x2 __A, f32x2 __C, f32x2 __B) {
  return __builtin_ppc_ps_sum0(__A, __C, __B);
}
__PS_INLINE f32x2 __PS_SUM1(f32x2 __A, f32x2 __C, f32x2 __B) {
  return __builtin_ppc_ps_sum1(__A, __C, __B);
}

/* Quantized paired-single load/store (W in [0, 1], I in [0, 7] constants) */
#define __PSQ_L(__P, __W, __I) __builtin_ppc_psq_l((__P), (__W), (__I))
#define __PSQ_LX(__P, __O, __W, __I)                                           \
  __builtin_ppc_psq_lx((__P), (__O), (__W), (__I))
#define __PSQ_ST(__P, __D, __W, __I)                                           \
  __builtin_ppc_psq_st((__P), (__D), (__W), (__I))
#define __PSQ_STX(__P, __O, __D, __W, __I)                                     \
  __builtin_ppc_psq_stx((__P), (__O), (__D), (__W), (__I))

/* Special-purpose register access (e.g. GQR0-GQR7 at SPR 912-919) */
#ifndef __MFSPR
#define __MFSPR(__SPR) ((unsigned int)__builtin_ppc_mfspr((__SPR)))
#endif
#ifndef __MTSPR
#define __MTSPR(__SPR, __VAL)                                                  \
  __builtin_ppc_mtspr((__SPR), (unsigned long)(__VAL))
#endif

/* Duplicate float into both PS0 and PS1 */
__PS_INLINE f32x2 __PS_FDUP(float __F) {
  return __builtin_ppc_ps_fdup(__F);
}

/* Splat forms, the result is duplicated in PS0 and PS1 of the destination */
#ifndef __GHS_NO_PS_SPLAT
__PS_INLINE f32x2 __PS_NEGS(float __B) {
  return __builtin_ppc_ps_negs(__B);
}
__PS_INLINE f32x2 __PS_RESS(float __B) {
  return __builtin_ppc_ps_ress(__B);
}
__PS_INLINE f32x2 __PS_ADDS(float __A, float __B) {
  return __builtin_ppc_ps_adds(__A, __B);
}
__PS_INLINE f32x2 __PS_SUBS(float __A, float __B) {
  return __builtin_ppc_ps_subs(__A, __B);
}
__PS_INLINE f32x2 __PS_MULS(float __A, float __B) {
  return __builtin_ppc_ps_muls(__A, __B);
}
__PS_INLINE f32x2 __PS_DIVS(float __A, float __B) {
  return __builtin_ppc_ps_divs(__A, __B);
}
__PS_INLINE f32x2 __PS_MADDS(float __M1, float __M2, float __A) {
  return __builtin_ppc_ps_madds(__M1, __M2, __A);
}
__PS_INLINE f32x2 __PS_NMADDS(float __M1, float __M2, float __A) {
  return __builtin_ppc_ps_nmadds(__M1, __M2, __A);
}
__PS_INLINE f32x2 __PS_MSUBS(float __M1, float __M2, float __S) {
  return __builtin_ppc_ps_msubs(__M1, __M2, __S);
}
__PS_INLINE f32x2 __PS_NMSUBS(float __M1, float __M2, float __S) {
  return __builtin_ppc_ps_nmsubs(__M1, __M2, __S);
}
#endif

/* Float forms, where some PS1 values are never read */
#ifdef __GHS_SAFE_PSFLOAT
#define __PS_MADDS0F(__M1, __M2, __A)                                          \
  __PS_MADDS0((__M1), __PS_FDUP(__M2), (__A))
#define __PS_MULS0F(__A, __C) __PS_MULS0((__A), __PS_FDUP(__C))
#define __PS_SUM0F(__A, __C, __B) __PS_SUM0(__PS_FDUP(__A), (__C), (__B))
#define __PS_SUM1F_(__A, __C, __B) __PS_SUM1(__PS_FDUP(__A), (__C), (__B))
#define __PS_SUM1_F(__A, __C, __B) __PS_SUM1((__A), __PS_FDUP(__C), (__B))
#define __PS_SUM1FF(__A, __C, __B)                                             \
  __PS_SUM1(__PS_FDUP(__A), __PS_FDUP(__C), (__B))
#else
__PS_INLINE f32x2 __PS_MADDS0F(f32x2 __M1, float __M2, f32x2 __A) {
  return __builtin_ppc_ps_madds0f(__M1, __M2, __A);
}
__PS_INLINE f32x2 __PS_MULS0F(f32x2 __A, float __C) {
  return __builtin_ppc_ps_muls0f(__A, __C);
}
__PS_INLINE f32x2 __PS_SUM0F(float __A, f32x2 __C, f32x2 __B) {
  return __builtin_ppc_ps_sum0f(__A, __C, __B);
}
__PS_INLINE f32x2 __PS_SUM1F_(float __A, f32x2 __C, f32x2 __B) {
  return __builtin_ppc_ps_sum1f_(__A, __C, __B);
}
__PS_INLINE f32x2 __PS_SUM1_F(f32x2 __A, float __C, f32x2 __B) {
  return __builtin_ppc_ps_sum1_f(__A, __C, __B);
}
__PS_INLINE f32x2 __PS_SUM1FF(float __A, float __C, f32x2 __B) {
  return __builtin_ppc_ps_sum1ff(__A, __C, __B);
}
#endif

#undef __PS_INLINE

#endif /* _PPC_PS_H */
