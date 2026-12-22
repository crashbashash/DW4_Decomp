#ifndef DW4_MATHS_IGMATRIX44FVU0_H
#define DW4_MATHS_IGMATRIX44FVU0_H

/* The Maths library's 4x4 products on VU0, for the functions that expand them in place. Every block is
 * `asm volatile`.
 *
 * A register holds one row of a matrix: vf1 to vf4 those of a, vf5 to vf8 those of b, vf9 to vf12 those of the product.
 * A row of the product is the rows of b weighted by the four numbers of a's row, with the sum so far in ACC:
 *     product[i] = a[i].x * b[0] + a[i].y * b[1] + a[i].z * b[2] + a[i].w * b[3]
 * lqc2 and sqc2 want an address on 16 bytes. From any other, `mtsab p, 0` and two lq with a qfsrv read 16 bytes; to any
 * other, sw writes the lowest of the four numbers, prot3w turns the next one down, and pcpyud brings the upper half down. */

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
        /* product[0] */
        vmulax.xyzw ACC, vf5, vf1x
        vmadday.xyzw ACC, vf6, vf1y
        vmaddaz.xyzw ACC, vf7, vf1z
        vmaddw.xyzw vf9, vf8, vf1w
        /* product[1] */
        vmulax.xyzw ACC, vf5, vf2x
        vmadday.xyzw ACC, vf6, vf2y
        vmaddaz.xyzw ACC, vf7, vf2z
        vmaddw.xyzw vf10, vf8, vf2w
        /* product[2] */
        vmulax.xyzw ACC, vf5, vf3x
        vmadday.xyzw ACC, vf6, vf3y
        vmaddaz.xyzw ACC, vf7, vf3z
        vmaddw.xyzw vf11, vf8, vf3w
        /* product[3] */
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

/* Loads two matrices from any address, a into vf1 to vf4 and b into vf5 to vf8. */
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
        /* product[0] */
        vmulax.xyzw ACC, vf5, vf1x
        vmadday.xyzw ACC, vf6, vf1y
        vmaddaz.xyzw ACC, vf7, vf1z
        vmaddw.xyzw vf9, vf8, vf1w
        /* product[1] */
        vmulax.xyzw ACC, vf5, vf2x
        vmadday.xyzw ACC, vf6, vf2y
        vmaddaz.xyzw ACC, vf7, vf2z
        vmaddw.xyzw vf10, vf8, vf2w
        /* product[2] */
        vmulax.xyzw ACC, vf5, vf3x
        vmadday.xyzw ACC, vf6, vf3y
        vmaddaz.xyzw ACC, vf7, vf3z
        vmaddw.xyzw vf11, vf8, vf3w
        /* product[3] */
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
        /* product[0] */
        qmfc2 a2, vf9
        sw a2, 0(product)
        prot3w a3, a2
        sw a3, 4(product)
        pcpyud a2, a2, a2
        sw a2, 8(product)
        prot3w a2, a2
        sw a2, 12(product)
        /* product[1] */
        qmfc2 a2, vf10
        sw a2, 16(product)
        prot3w a3, a2
        sw a3, 20(product)
        pcpyud a2, a2, a2
        sw a2, 24(product)
        prot3w a2, a2
        sw a2, 28(product)
        /* product[2] */
        qmfc2 a2, vf11
        sw a2, 32(product)
        prot3w a3, a2
        sw a3, 36(product)
        pcpyud a2, a2, a2
        sw a2, 40(product)
        prot3w a2, a2
        sw a2, 44(product)
        /* product[3] */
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
