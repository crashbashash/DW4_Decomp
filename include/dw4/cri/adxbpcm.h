/* CRI ADXB: what the readers of plain sound files share (AIFF, AU, SPSD and WAV; src/cri/adxaiff.c, adxau.c,
 * adxspsd.c, adxwav.c): their header words and the frame of their decode steps. */
#ifndef DW4_CRI_ADXBPCM_H
#define DW4_CRI_ADXBPCM_H

#include "dw4/cri/adxb.h"

/* Little-endian reads at any address, and the swaps for the files that are big-endian. */
#define GET16(p) ((p)[0] | ((p)[1] << 8))
#define GET32(p) ((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24))
#define SWAP16(x) (((x) >> 8) | (((x) << 8) & 0xFF00))
#define SWAP32(x) ((((x) >> 24) & 0xFF) | (((x) >> 8) & 0xFF00) | (((x) << 8) & 0xFF0000) | ((x) << 24))

#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* Hands the samples of a finished step to the output. */
static inline void adxb_pcm_end_step(AdxbObj *adxb)
{
    if (adxb->stat == ADXB_STAT_DECODE) {
        adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
        adxb->stat = ADXB_STAT_DECEND;
    }
}

#endif
