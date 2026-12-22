/* UTY: unrolled copies and fills in bytes and in words (Dword is a 32-bit word here), used by the CRI video libraries. */
#include "dw4/cri/mps.h"

/* memcpy: first the bytes left over by blocks of 32, one by one, then the blocks. Four are read before four are written. */
void UTY_MemcpyByte(void *dst, void *src, unsigned int n) {
    char *to = dst;
    char *from = src;
    int i;
    int byte0, byte1, byte2, byte3;

    for (i = n & 31; i != 0; i--) {
        *to++ = *from++;
    }
    for (n >>= 5; n != 0; n--) {
        byte0 = *from++; byte1 = *from++; byte2 = *from++; byte3 = *from++;
        to[0] = byte0; to[1] = byte1; to[2] = byte2; to[3] = byte3;
        byte0 = *from++; byte1 = *from++; byte2 = *from++; byte3 = *from++;
        to[4] = byte0; to[5] = byte1; to[6] = byte2; to[7] = byte3;
        byte0 = *from++; byte1 = *from++; byte2 = *from++; byte3 = *from++;
        to[8] = byte0; to[9] = byte1; to[10] = byte2; to[11] = byte3;
        byte0 = *from++; byte1 = *from++; byte2 = *from++; byte3 = *from++;
        to[12] = byte0; to[13] = byte1; to[14] = byte2; to[15] = byte3;
        to += 16;
        byte0 = *from++; byte1 = *from++; byte2 = *from++; byte3 = *from++;
        to[0] = byte0; to[1] = byte1; to[2] = byte2; to[3] = byte3;
        byte0 = *from++; byte1 = *from++; byte2 = *from++; byte3 = *from++;
        to[4] = byte0; to[5] = byte1; to[6] = byte2; to[7] = byte3;
        byte0 = *from++; byte1 = *from++; byte2 = *from++; byte3 = *from++;
        to[8] = byte0; to[9] = byte1; to[10] = byte2; to[11] = byte3;
        byte0 = *from++; byte1 = *from++; byte2 = *from++; byte3 = *from++;
        to[12] = byte0; to[13] = byte1; to[14] = byte2; to[15] = byte3;
        to += 16;
    }
}

/* memcpy of n words of 4 bytes: first the words left over by blocks of 16, one by one, then the blocks. */
void UTY_MemcpyDword(void *dst, void *src, unsigned int n) {
    int *to = dst;
    int *from = src;
    int i;
    int word0, word1, word2, word3;

    for (i = n & 15; i != 0; i--) {
        *to++ = *from++;
    }
    for (n >>= 4; n != 0; n--) {
        word0 = *from++; word1 = *from++; word2 = *from++; word3 = *from++;
        to[0] = word0; to[1] = word1; to[2] = word2; to[3] = word3;
        word0 = *from++; word1 = *from++; word2 = *from++; word3 = *from++;
        to[4] = word0; to[5] = word1; to[6] = word2; to[7] = word3;
        word0 = *from++; word1 = *from++; word2 = *from++; word3 = *from++;
        to[8] = word0; to[9] = word1; to[10] = word2; to[11] = word3;
        word0 = *from++; word1 = *from++; word2 = *from++; word3 = *from++;
        to[12] = word0; to[13] = word1; to[14] = word2; to[15] = word3;
        to += 16;
    }
}

/* Both fills work backwards from the end: the remainder first, then blocks of 16. */
void UTY_MemsetByte(void *dst, char value, unsigned int count) {
    char *p = (char *)dst + count;
    unsigned int n;

    for (n = count & 15; n != 0; n--) {
        *--p = value;
    }
    for (count >>= 4; count != 0; count--) {
        *--p = value; *--p = value; *--p = value; *--p = value;
        *--p = value; *--p = value; *--p = value; *--p = value;
        *--p = value; *--p = value; *--p = value; *--p = value;
        *--p = value; *--p = value; *--p = value; *--p = value;
    }
}

void UTY_MemsetDword(void *dst, int value, unsigned int count) {
    int *p = (int *)dst + count;
    unsigned int n;

    for (n = count & 15; n != 0; n--) {
        *--p = value;
    }
    for (count >>= 4; count != 0; count--) {
        *--p = value; *--p = value; *--p = value; *--p = value;
        *--p = value; *--p = value; *--p = value; *--p = value;
        *--p = value; *--p = value; *--p = value; *--p = value;
        *--p = value; *--p = value; *--p = value; *--p = value;
    }
}

void MPSDEC_Init(void) {
}

void MPSDEC_Finish(void) {
}
