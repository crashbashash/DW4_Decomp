/* SFCRE: what kind of file a buffer begins with, and the values a handle for it is created with (SFD_AnalyCreInf, for MWSFD). It
 * knows system streams, and MPEG video, ADX and MPEG audio on their own. */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/mcp.h"
#include <string.h>
#include "dw4/cri/mpv.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdmods.h"

#define PKET_HDR_LEN 6      /* a packet's start code and length */

/* The fields of an MPEG audio frame header (ISO/IEC 11172-3, 2.4.1.3). */
typedef struct SfdMpaHdr {
    unsigned char layer;
    unsigned char protection;
    unsigned char bitrate;
    unsigned char sfreq;
    unsigned char padding;
    unsigned char priv;
    unsigned char mode;
    unsigned char modeExt;
    unsigned char copyright;
    unsigned char original;
    unsigned char emphasis;
} SfdMpaHdr;

/* values no header has */
#define MPA_LAYER_RESERVED 0
#define MPA_BITRATE_FORBIDDEN 15
#define MPA_SFREQ_RESERVED 3

/* frames per second x 1000, by the sequence header's frame_rate_code */
static const int sfcre_mpv_picrate[10] = {0, 23976, 24000, 25000, 29970, 30000, 50000, 59940, 60000, 0};
/* channels, by the audio frame header's mode */
static const int sfcre_aau_ch[4] = {2, 2, 2, 1};
/* Hz, by the sampling frequency index */
static const int sfcre_aau_freq[4] = {44100, 48000, 32000, 0};
/* kbit/s, by the header's layer field (0 reserved, 1 layer III, 2 layer II, 3 layer I) and bitrate index */
static const int sfcre_aau_bitrate[4][16] = {
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, 32, 40, 48, 56, 64, 80, 96, 112, 128, 160, 192, 224, 256, 320, -1},
    {-1, 32, 48, 56, 64, 80, 96, 112, 128, 160, 192, 224, 256, 320, 384, -1},
    {-1, 32, 64, 96, 128, 160, 192, 224, 256, 288, 320, 352, 384, 416, 448, -1}
};
/* samples per frame, by the layer field */
static const int sfcre_aau_const_siz[4] = {-1, 1152, 1152, 384};

static SfdMpaHdr sfcre_aauhdr = {0};
static unsigned char sfcre_tmpbuf[2048];
static SfdHdrInf sfcre_fhd;

int sfcre_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf);
void sfcre_SetDflCreInf(SfdAnaInf *inf);
int sfana_ChkReserved(unsigned char *buf, int size, SfdAnaInf *inf);
int sfcre_AnalyMps(unsigned char *buf, int size, SfdAnaInf *inf);
int sfcre_AnalyPackSiz(unsigned char *buf, int size, int *muxRate);
void sfcre_AnalyMuxRate(unsigned char *pack, int size, int *muxRate);
void sfcre_AnalySfh(unsigned char *buf, int size, SfdAnaInf *inf);
void sfcre_ProcessHdr(unsigned char *p, int size, SfdHdrInf *hdr);
void sfcre_AnalyAudio(unsigned char *buf, int size, SfdAnaInf *inf);
unsigned char *sfcre_SearchMpsDelim(unsigned char *p, int size, int kind);
unsigned char *sfcre_GetPketData(unsigned char *pes, int size);
int sfcre_AnalyAdx(unsigned char *buf, int size, SfdAnaInf *inf);
int sfcre_AnalyAdxAlign4(unsigned char *buf, int size, SfdAnaInf *inf);
int sfcre_AnalyMpa(unsigned char *buf, int size, SfdAnaInf *inf);
unsigned char *sfcre_SerachMpaAau(SfdMpaHdr *hdr, unsigned char *p, int size);
void sfcre_ReadAauHdr(SfdMpaHdr *hdr, unsigned char *p);
int sfcre_AnalyMpv(unsigned char *buf, int size, SfdAnaInf *inf);

/* Finds out from the first `size` bytes of a file what it is. isAv: there is a decoder for its video or audio. found: that, or
 * its packs are not evenly spaced (packSize -1). Audio in MPEG format is recognised but has no decoder here, so alone it sets
 * neither. */
void SFD_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf) {
    int cs;

    SFLIB_LockCs(&cs);
    sfcre_AnalyCreInf(buf, size, inf);
    if (inf->video != 0 || inf->audio != 0 || inf->packSize == -1) {
        inf->found = 1;
    }
    if (inf->video != 0 || inf->audio != 0) {
        inf->isAv = 1;
    }
    SFLIB_UnlockCs(&cs);
}

int sfcre_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf) {
    int found;

    sfcre_SetDflCreInf(inf);
    found = sfana_ChkReserved(buf, size, inf);
    if (found != 0) {
        return found;
    }
    found = sfcre_AnalyMps(buf, size, inf);
    if (found != 0) {
        return found;
    }
    found = sfcre_AnalyMpv(buf, size, inf);
    if (found != 0) {
        return found;
    }
    found = sfcre_AnalyAdx(buf, size, inf);
    if (found != 0) {
        return found;
    }
    found = sfcre_AnalyMpa(buf, size, inf);
    if (found != 0) {
        return found;
    }
    return 0;
}

void sfcre_SetDflCreInf(SfdAnaInf *inf) {
    memset(inf, 0, sizeof(SfdAnaInf));
    inf->found = 0;
    inf->isAv = 0;
    inf->system = 0;
    inf->video = 0;
    inf->audio = 0;
    inf->packSize = 0;
    inf->width = 0;
    inf->height = 0;
    inf->bps = 0;
    inf->frameRate = 0;
    inf->vbvSize = 0;
    inf->nch = 0;
    inf->sfreq = 0;
}

/* Asked before the formats the library knows, and recognises nothing (0) in this build. Which format it was for is not
 * known. */
int sfana_ChkReserved(unsigned char *buf, int size, SfdAnaInf *inf) {
    return 0;
}

/* A system stream: its pack size and byte rate, then what is in it, by the CRI header and by its first packets. 0 when it is
 * none. */
int sfcre_AnalyMps(unsigned char *buf, int size, SfdAnaInf *inf) {
    int muxRate;
    int packSize;

    packSize = sfcre_AnalyPackSiz(buf, size, &muxRate);
    if (packSize == 0) {
        return 0;
    }
    inf->packSize = packSize;
    if (packSize == -1) {
        return 1;
    }
    if (muxRate > 0) {
        inf->bps = muxRate * MPS_MUXRATE_UNIT;
    }
    inf->system = (void *)SFD_tr_sd_mps;
    sfcre_AnalySfh(buf, size, inf);
    sfcre_AnalyAudio(buf, size, inf);
    sfcre_AnalyMpv(buf, size, inf);
    return 1;
}

/* The distance between the first three pack headers. -1 when it is not the same twice or the first one is not at a multiple of
 * it, 0 when there are not three. */
int sfcre_AnalyPackSiz(unsigned char *buf, int size, int *muxRate) {
    unsigned char *first;
    unsigned char *second;
    unsigned char *third;
    int offset;
    int rest;
    int gap;

    *muxRate = 0;
    first = sfcre_SearchMpsDelim(buf, size, MPS_SC_PACK);
    offset = first - buf;
    rest = size - offset;
    if (first == 0) {
        return 0;
    }
    second = sfcre_SearchMpsDelim(first + 1, rest - 1, MPS_SC_PACK);
    if (second == 0) {
        return 0;
    }
    third = sfcre_SearchMpsDelim(second + 1, size - (second - buf) - 1, MPS_SC_PACK);
    if (third == 0) {
        return 0;
    }
    gap = second - first;
    if (gap != third - second) {
        return -1;
    }
    if (offset % gap != 0) {
        return -1;
    }
    sfcre_AnalyMuxRate(first, rest, muxRate);
    return gap;
}

void sfcre_AnalyMuxRate(unsigned char *pack, int size, int *muxRate) {
    MpsPackHd hd;
    int consumed;
    int flags;
    MpsHn *mps;

    mps = MPS_Create();
    if (mps != 0) {
        MPS_DecHd(mps, pack, size, &consumed, &flags);
        if (flags & MPS_SC_PACK) {
            MPS_GetPackHd(mps, &hd);
            MPS_Destroy(mps);
            *muxRate = hd.muxRate;
        }
    }
}

/* Reads the CRI header from one of the first four packs. */
void sfcre_AnalySfh(unsigned char *buf, int size, SfdAnaInf *inf) {
    int packSize = inf->packSize;
    int i;
    SfdHdrInf *hdr;

    for (i = 0; ; i++) {
        if (SFHDS_IsSfdHeader(buf, size) != 0) {
            break;
        }
        size -= packSize;
        buf += packSize;
        if (i >= 3 || size <= 0) {
            return;
        }
    }
    hdr = &sfcre_fhd;
    hdr->valid = 0;
    sfcre_ProcessHdr(buf, size, hdr);
    if (hdr->valid == 0) {
        return;
    }
    if (hdr->byteRate > 0) {
        inf->bps = hdr->byteRate;
    }
    if (hdr->video.width > 0) {
        inf->width = hdr->video.width;
    }
    if (hdr->video.height > 0) {
        inf->height = hdr->video.height;
    }
    if (hdr->video.frameRate > 0) {
        inf->frameRate = hdr->video.frameRate;
        inf->video = SFD_tr_vd_mpv;
    }
}

/* Copies a CRI header from the file into hdr, no more than hdr->data holds, and has it analysed: that fills in the rest of
 * hdr. */
void sfcre_ProcessHdr(unsigned char *p, int size, SfdHdrInf *hdr) {
    int n = size <= (int)sizeof(hdr->data) ? size : sizeof(hdr->data);

    MEM_Copy(hdr->data, p, n);
    hdr->size = n;
    SFHDS_ProcessHdr(hdr);
}

void sfcre_AnalyAudio(unsigned char *buf, int size, SfdAnaInf *inf) {
    unsigned char *end = buf + size;
    int packSize = inf->packSize;
    unsigned char *pes;
    unsigned char *data;
    int n;
    int skip;

    while (size > 0) {
        pes = sfcre_SearchMpsDelim(buf, size, MPS_SC_PES);
        if (pes == 0) {
            break;
        }
        if (pes[3] >= MPS_STMID_AUDIO && pes[3] < MPS_STMID_VIDEO) {
            data = sfcre_GetPketData(pes, end - pes);
            n = packSize;
            if (end - data < n) {
                n = end - data;
            }
            if (sfcre_AnalyAdx(data, n, inf) != 0) {
                break;
            }
            if (sfcre_AnalyMpa(data, n, inf) != 0) {
                break;
            }
        }
        skip = pes - buf + 1;
        buf += skip;
        size -= skip;
    }
}

unsigned char *sfcre_SearchMpsDelim(unsigned char *p, int size, int kind) {
    while (size >= 4) {
        if (MPS_CheckDelim(p) == kind) {
            return p;
        }
        size--;
        p++;
    }
    return 0;
}

/* Where the data of a packet begins. Without a free MPS handle it is taken to follow the start code and the length. */
unsigned char *sfcre_GetPketData(unsigned char *pes, int size) {
    MpsHn *mps;
    int consumed;
    int flags;

    mps = MPS_Create();
    if (mps == 0) {
        return pes + (size < PKET_HDR_LEN + 1 ? size : PKET_HDR_LEN);
    }
    MPS_DecHd(mps, pes, size, &consumed, &flags);
    MPS_Destroy(mps);
    return pes + consumed;
}

int sfcre_AnalyAdx(unsigned char *buf, int size, SfdAnaInf *inf) {
    if (sfcre_AnalyAdxAlign4(buf, size, inf) != 0) {
        return 1;
    }
    if (sfcre_AnalyAdxAlign4(buf + 2, size - 2, inf) != 0) {
        return 1;
    }
    if (sfcre_AnalyAdxAlign4(buf + 1, size - 1, inf) != 0) {
        return 1;
    }
    return sfcre_AnalyAdxAlign4(buf + 3, size - 3, inf) != 0;
}

int sfcre_AnalyAdxAlign4(unsigned char *buf, int size, SfdAnaInf *inf) {
    unsigned char *p;
    int hdrSize;

    if (size > (int)sizeof(sfcre_tmpbuf)) {
        size = sizeof(sfcre_tmpbuf);
    }
    memcpy(sfcre_tmpbuf, buf, size);
    p = sfcre_tmpbuf;
    for (; size > 0; size -= 4, p += 4) {
        if (SFADXT_IsHeader(p, size, &hdrSize) != 0) {
            inf->audio = SFD_tr_ad_adxt;
            inf->nch = p[7]; /* the ADX header's fields */
            inf->sfreq = (p[8] << 24) | (p[9] << 16) | (p[10] << 8) | p[11];
            return 1;
        }
    }
    return 0;
}

int SFCRE_AnalyMpaBitrate(unsigned char *p, int size) {
    SfdMpaHdr hdr;
    int kbps;

    if (sfcre_SerachMpaAau(&hdr, p, size) == 0) {
        return -1;
    }
    kbps = sfcre_aau_bitrate[hdr.layer][hdr.bitrate];
    if (kbps == -1) {
        return -1;
    }
    return kbps * 1000;
}

/* The bytes of an MPEG audio frame (AAU, access unit): its samples at the bit rate; -1 when there is none or it has no fixed bit
 * rate. */
int SFCRE_AnalyAauSiz(unsigned char *buf, int size) {
    SfdMpaHdr hdr;
    int kbps;

    if (sfcre_SerachMpaAau(&hdr, buf, size) == 0) {
        return -1;
    }
    kbps = sfcre_aau_bitrate[hdr.layer][hdr.bitrate];
    if (kbps == -1) {
        return -1;
    }
    return sfcre_aau_const_siz[hdr.layer] * kbps * 1000 / (sfcre_aau_freq[hdr.sfreq] * 8);
}

/* The library has no module for MPEG audio: inf->audio stays 0. */
int sfcre_AnalyMpa(unsigned char *buf, int size, SfdAnaInf *inf) {
    SfdMpaHdr hdr;

    if (sfcre_SerachMpaAau(&hdr, buf, size) == 0) {
        return 0;
    }
    inf->audio = 0;
    inf->nch = sfcre_aau_ch[hdr.mode];
    inf->sfreq = sfcre_aau_freq[hdr.sfreq];
    sfcre_aauhdr = hdr;
    return 1;
}

/* Looks for an MPEG audio frame header, whose fields it reads into hdr; 0 when there is none. */
unsigned char *sfcre_SerachMpaAau(SfdMpaHdr *hdr, unsigned char *p, int size) {
    for (; size >= 4; size--, p++) {
        if (p[0] == 0xFF && (p[1] & 0xF8) == 0xF8) { /* 12 bits of 1, and the ID bit of MPEG-1 */
            sfcre_ReadAauHdr(hdr, p);
            if (hdr->layer != MPA_LAYER_RESERVED && hdr->bitrate != MPA_BITRATE_FORBIDDEN && hdr->sfreq != MPA_SFREQ_RESERVED) {
                return p;
            }
        }
    }
    return 0;
}

/* Takes an MPEG audio frame header apart; its first byte is part of the syncword. */
void sfcre_ReadAauHdr(SfdMpaHdr *hdr, unsigned char *p) {
    unsigned char idByte = p[1];
    unsigned char rateByte = p[2];
    unsigned char modeByte = p[3];

    hdr->layer = (idByte >> 1) & 3;
    hdr->protection = idByte & 1;
    hdr->bitrate = rateByte >> 4;
    hdr->sfreq = (rateByte >> 2) & 3;
    hdr->padding = (rateByte >> 1) & 1;
    hdr->priv = rateByte & 1;
    hdr->mode = modeByte >> 6;
    hdr->modeExt = (modeByte >> 4) & 3;
    hdr->copyright = (modeByte >> 3) & 1;
    hdr->original = (modeByte >> 2) & 1;
    hdr->emphasis = modeByte & 3;
}

/* The first sequence header (ISO/IEC 11172-2, 2.4.2.3) with valid values gives the picture size, rates and VBV size. */
int sfcre_AnalyMpv(unsigned char *buf, int size, SfdAnaInf *inf) {
    unsigned char *seq;
    unsigned char b4, b5, b6, b7, b8, b9, b10, b11;
    int used;

    while (size > 0) {
        seq = MPV_SearchDelim(buf, size, MPV_DLM_SEQ);
        if (seq == 0) {
            return 0;
        }
        used = seq - buf;
        used++;
        size -= used;
        buf += used;
        b4 = seq[4];
        b5 = seq[5];
        b6 = seq[6];
        b7 = seq[7];
        b8 = seq[8];
        b9 = seq[9];
        b10 = seq[10];
        b11 = seq[11];
        if ((b7 >> 4) == 0) {
            continue;
        }
        b7 &= 0xF;
        if (b7 < 1 || b7 > 8) {
            continue;
        }
        if ((b10 >> 5) & 1) { /* the marker bit */
            inf->width = (b4 << 4) | (b5 >> 4);
            inf->height = ((b5 & 0xF) << 8) | b6;
            if (inf->bps == 0) { /* bytes per second, from units of 400 bits */
                inf->bps = ((b8 << 10) | (b9 << 2) | (b10 >> 6)) * 50;
            }
            inf->frameRate = sfcre_mpv_picrate[b7];
            inf->video = SFD_tr_vd_mpv;
            inf->vbvSize = (((b10 & 0x1F) << 5) | (b11 >> 3)) * 2048;
            break;
        }
    }
    return 1;
}
