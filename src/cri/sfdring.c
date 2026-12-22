/* SFPTS: the time stamps of the packets in a ring. They are queued with the address and size of the packet's data
 * (SFPTS_WritePtsQue, by the demultiplexer) and looked up by the address of a picture (SFPTS_ReadPtsQue, by sfmpv.c). */
#include "dw4/cri/sfdply.h"
#include <string.h>
#include "dw4/cri/sfd.h"

void sfpts_SetupPtsQue(SfdRing *ring, char *buffer, int size);
int sfpts_WritePtsQueSub(SfdRing *ring, SfdItem *item, int *full);
void sfpts_ReadPtsQueSub(SfdRing *ring, unsigned int pos, SfdItem *out, unsigned int base, unsigned int span);
int sfpts_SearchPtsQue(SfdRing *ring, unsigned int pos, unsigned int base, unsigned int span);

void SFPTS_InitPtsQue(void *ringp) {
    SfdRing *ring = ringp;
    ring->items = 0;
    ring->size = 0;
    ring->count = 0;
    ring->wr = 0;
    ring->rd = 0;
}

int SFD_SetVideoPts(void *sfd, void *data, int size) {
    SfdPly *hn = sfd;
    if (data == 0 || size <= 0) {
        return 0;
    }
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_VIDEO_PTS));
    }
    sfpts_SetupPtsQue(&hn->buf[SFD_BUF_VIDEO].u.ring.ptsque, data, size);
    return 0;
}

void sfpts_SetupPtsQue(SfdRing *ring, char *buffer, int size) {
    char *base = (char *)(((int)buffer + 7) & ~7);
    int usable = size - (base - buffer);
    memset(base, 0, usable);
    ring->items = (SfdItem *)base;
    ring->size = usable / (int)sizeof(SfdItem);
    ring->count = 0;
    ring->wr = 0;
    ring->rd = 0;
}

/* Queues a time stamp for data that goes into buffer `index`. A buffer without a queue, or a stamp before 0, is no error; a full
 * queue is. */
int SFPTS_WritePtsQue(void *sfd, int index, SfdItem *item, int *full) {
    SfdPly *hn = sfd;
    SfdRing *ring;
    *full = 0;
    if (item->pos < 0) {
        return 0;
    }
    ring = &hn->buf[index].u.ring.ptsque;
    if (ring->items == 0) {
        return 0;
    }
    if (sfpts_WritePtsQueSub(ring, item, full) == -1) {
        return SFLIB_SetErr(hn, SFD_ERR_PTSQUE_FULL);
    }
    return 0;
}

int sfpts_WritePtsQueSub(SfdRing *ring, SfdItem *item, int *full) {
    int wr;
    if (ring->count == ring->size) {
        *full = 1;
        return -1;
    }
    wr = ring->wr;
    ring->items[wr] = *item;
    ring->wr = (wr + 1 < ring->size) ? wr + 1 : wr + 1 - ring->size;
    ring->count++;
    if (ring->count >= ring->size) {
        *full = 1;
    } else {
        *full = 0;
    }
    return 0;
}

/* The time stamp for the data at address pos, out->pos -1 for none; the entries before it are dropped. The ring's extra bytes
 * behind its end are a copy of its start, so an address there stands for one `span` lower. */
int SFPTS_ReadPtsQue(SfdPly *hn, int index, unsigned int pos, SfdItem *out) {
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent;
    SfdRing *ring;
    SfdSupplyPrm *sup;
    unsigned int span;
    unsigned int base;
    out->pos = -1;
    ent = &ents[index];
    ring = &ent->u.ring.ptsque;
    sup = &ent->u.ring.sup;
    span = sup->size;
    base = (unsigned int)sup->buf;
    if (ring->items == 0) {
        return 0;
    }
    sfpts_ReadPtsQueSub(ring, pos < base + span ? pos : pos - span, out, base, span);
    return 0;
}

void sfpts_ReadPtsQueSub(SfdRing *ring, unsigned int pos, SfdItem *out, unsigned int base, unsigned int span) {
    int skip;
    int rd;
    if (ring->count == 0) {
        return;
    }
    skip = sfpts_SearchPtsQue(ring, pos, base, span);
    if (skip == -1) {
        return;
    }
    rd = ring->rd + skip;
    if (rd >= ring->size) {
        rd -= ring->size;
    }
    ring->rd = rd;
    ring->count -= skip;
    *out = ring->items[rd];
}

/* The number of the entry whose data holds pos, -1 for none. The ring of the data is span bytes from base on; an entry may go on
 * from its end at its start. */
int sfpts_SearchPtsQue(SfdRing *ring, unsigned int pos, unsigned int base, unsigned int span) {
    int size = ring->size;
    unsigned int end = base + span;
    int rd = ring->rd;
    int n;
    SfdItem *item;
    unsigned int start;
    unsigned int stop;
    for (n = 0; n < ring->count; n++) {
        item = &ring->items[rd];
        start = item->addr;
        stop = start + item->size;
        if (stop <= end) {
            if (pos >= start && pos < stop) {
                return n;
            }
        } else if ((pos >= start && pos < end) || (pos >= base && pos < stop - span)) {
            return n;
        }
        rd = (rd + 1 < size) ? rd + 1 : rd + 1 - size;
    }
    return -1;
}

int SFPTS_IsPtsQueFull(void *sfd, int index) {
    SfdPly *hn = sfd;
    SfdRing *ring = &hn->buf[index].u.ring.ptsque;
    if (ring->items == 0) {
        return 0;
    }
    return ring->count >= ring->size;
}
