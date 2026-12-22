#ifndef DW4_IGMATRIX44FVU0_H
#define DW4_IGMATRIX44FVU0_H

/* The Maths library's 4x4 products on VU0, for the functions that expand them in place. Every block is
 * `asm volatile`. */

/* product = a * b, all three 16-byte aligned. */
static inline void MultiplyAlignedMatrices(float *product, const float *a, const float *b) {
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 16(a)
        lqc2 vf3, 32(a)
        lqc2 vf4, 48(a)
        lqc2 vf5, 0(b)
        lqc2 vf6, 16(b)
        lqc2 vf7, 32(b)
        lqc2 vf8, 48(b)
        vmulax.xyzw ACC, vf5, vf1x
        vmadday.xyzw ACC, vf6, vf1y
        vmaddaz.xyzw ACC, vf7, vf1z
        vmaddw.xyzw vf9, vf8, vf1w
        vmulax.xyzw ACC, vf5, vf2x
        vmadday.xyzw ACC, vf6, vf2y
        vmaddaz.xyzw ACC, vf7, vf2z
        vmaddw.xyzw vf10, vf8, vf2w
        vmulax.xyzw ACC, vf5, vf3x
        vmadday.xyzw ACC, vf6, vf3y
        vmaddaz.xyzw ACC, vf7, vf3z
        vmaddw.xyzw vf11, vf8, vf3w
        vmulax.xyzw ACC, vf5, vf4x
        vmadday.xyzw ACC, vf6, vf4y
        vmaddaz.xyzw ACC, vf7, vf4z
        vmaddw.xyzw vf12, vf8, vf4w
        sqc2 vf9, 0(product)
        sqc2 vf10, 16(product)
        sqc2 vf11, 32(product)
        sqc2 vf12, 48(product)
    }
}

/* Loads two matrices with no alignment, a into $vf1-$vf4 and b into $vf5-$vf8. */
static inline void LoadUnalignedMatrices(const float *a, const float *b) {
    asm volatile {
        mtsab a, 0
        lq a2, 0(a)
        lq a3, 16(a)
        qfsrv a2, a3, a2
        qmtc2 a2, vf1
        lq a2, 32(a)
        qfsrv a3, a2, a3
        qmtc2 a3, vf2
        lq a3, 48(a)
        qfsrv a2, a3, a2
        qmtc2 a2, vf3
        lq a2, 64(a)
        qfsrv a3, a2, a3
        qmtc2 a3, vf4
        mtsab b, 0
        lq a2, 0(b)
        lq a3, 16(b)
        qfsrv a2, a3, a2
        qmtc2 a2, vf5
        lq a2, 32(b)
        qfsrv a3, a2, a3
        qmtc2 a3, vf6
        lq a3, 48(b)
        qfsrv a2, a3, a2
        qmtc2 a2, vf7
        lq a2, 64(b)
        qfsrv a3, a2, a3
        qmtc2 a3, vf8
    }
}

/* As LoadUnalignedMatrices, testing each matrix's own alignment. */
static inline void LoadMatrices(const float *a, const float *b) {
    asm volatile {
        andi a2, a, 15
        mtsab a, 0
        beqz a2, aAligned
        lq a2, 0(a)
        lq a3, 16(a)
        qfsrv a2, a3, a2
        qmtc2 a2, vf1
        lq a2, 32(a)
        qfsrv a3, a2, a3
        qmtc2 a3, vf2
        lq a3, 48(a)
        qfsrv a2, a3, a2
        qmtc2 a2, vf3
        lq a2, 64(a)
        qfsrv a3, a2, a3
        qmtc2 a3, vf4
        b aLoaded
    aAligned:
        lqc2 vf1, 0(a)
        lqc2 vf2, 16(a)
        lqc2 vf3, 32(a)
        lqc2 vf4, 48(a)
    aLoaded:
        andi a2, b, 15
        mtsab b, 0
        beqz a2, bAligned
        lq a2, 0(b)
        lq a3, 16(b)
        qfsrv a2, a3, a2
        qmtc2 a2, vf5
        lq a2, 32(b)
        qfsrv a3, a2, a3
        qmtc2 a3, vf6
        lq a3, 48(b)
        qfsrv a2, a3, a2
        qmtc2 a2, vf7
        lq a2, 64(b)
        qfsrv a3, a2, a3
        qmtc2 a3, vf8
        b bLoaded
    bAligned:
        lqc2 vf5, 0(b)
        lqc2 vf6, 16(b)
        lqc2 vf7, 32(b)
        lqc2 vf8, 48(b)
    bLoaded:
    }
}

/* product = a * b of the loaded matrices; product may be unaligned. */
static inline void MultiplyLoadedMatrices(float *product) {
    asm volatile {
        vmulax.xyzw ACC, vf5, vf1x
        vmadday.xyzw ACC, vf6, vf1y
        vmaddaz.xyzw ACC, vf7, vf1z
        vmaddw.xyzw vf9, vf8, vf1w
        vmulax.xyzw ACC, vf5, vf2x
        vmadday.xyzw ACC, vf6, vf2y
        vmaddaz.xyzw ACC, vf7, vf2z
        vmaddw.xyzw vf10, vf8, vf2w
        vmulax.xyzw ACC, vf5, vf3x
        vmadday.xyzw ACC, vf6, vf3y
        vmaddaz.xyzw ACC, vf7, vf3z
        vmaddw.xyzw vf11, vf8, vf3w
        vmulax.xyzw ACC, vf5, vf4x
        vmadday.xyzw ACC, vf6, vf4y
        vmaddaz.xyzw ACC, vf7, vf4z
        vmaddw.xyzw vf12, vf8, vf4w
        andi a2, product, 15
        bnez a2, productUnaligned
        sqc2 vf9, 0(product)
        sqc2 vf10, 16(product)
        sqc2 vf11, 32(product)
        sqc2 vf12, 48(product)
        b productStored
    productUnaligned:
        qmfc2 a2, vf9
        sw a2, 0(product)
        prot3w a3, a2
        sw a3, 4(product)
        pcpyud a2, a2, a2
        sw a2, 8(product)
        prot3w a2, a2
        sw a2, 12(product)
        qmfc2 a2, vf10
        sw a2, 16(product)
        prot3w a3, a2
        sw a3, 20(product)
        pcpyud a2, a2, a2
        sw a2, 24(product)
        prot3w a2, a2
        sw a2, 28(product)
        qmfc2 a2, vf11
        sw a2, 32(product)
        prot3w a3, a2
        sw a3, 36(product)
        pcpyud a2, a2, a2
        sw a2, 40(product)
        prot3w a2, a2
        sw a2, 44(product)
        qmfc2 a2, vf12
        sw a2, 48(product)
        prot3w a3, a2
        sw a3, 52(product)
        pcpyud a2, a2, a2
        sw a2, 56(product)
        prot3w a2, a2
        sw a2, 60(product)
    productStored:
    }
}

/* product = a * b, with no alignment requirement. */
static inline void MultiplyMatrices(float *product, const float *a, const float *b) {
    if ((((unsigned int)product | ((unsigned int)a | (unsigned int)b)) & 15) == 0) {
        MultiplyAlignedMatrices(product, a, b);
    } else {
        LoadUnalignedMatrices(a, b);
        MultiplyLoadedMatrices(product);
    }
}

#endif
