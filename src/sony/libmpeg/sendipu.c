/* sendipu.c - feeding the bit stream to the image processing unit (libmpeg.a sendipu.o). */
#include "dw4/sony/eeregs.h"
#include "dw4/sony/libmpeg.h"
#include "dw4/sony/libkernl.h"


/* the most one tag sends */
#define MAX_TRANSFER_BYTES (0xfff4 * 16)

/* Feeds `size` bytes of bitstream (a multiple of 16) to the IPU through channel 4, one chain tag per transfer:
 * REF tags while data remains, REFE on the last. */
void _sendDataToIPU(_sceMpegDecoder *dec, unsigned char *data, int size)
{
    unsigned long long *tag = (unsigned long long *)(((unsigned int)dec->ipu_tags + 15) >> 4 << 4);
    unsigned long long *first = tag;
    int intr;

    while (size > 0) {
        int chunk = size < MAX_TRANSFER_BYTES ? size : MAX_TRANSFER_BYTES;
        unsigned long long addr = DMA_ADDR(data);
        unsigned long long ref = DMA_TAG_REF;
        int qwc = (chunk + 15) / 16;
        unsigned long long id;

        size -= chunk;
        id = size ? ref : DMA_TAG_REFE;
        *tag = (addr << 32) | (id << 28) | (unsigned int)qwc;
        __asm__("sync");
        data += chunk;
        tag += 2;
    }
    FlushCache(0);
    intr = DIntr();
    D4_TADR = DMA_ADDR(first);
    D4_QWC = 0;
    D4_CHCR = D_CHCR_STR | D_CHCR_MOD_CHAIN | D_CHCR_DIR;
    if (intr) {
        EIntr();
    }
}
