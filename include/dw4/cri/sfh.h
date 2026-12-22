/* CRI SFH: reads the header sector of a Sofdec stream. */
#ifndef DW4_CRI_SFH_H
#define DW4_CRI_SFH_H

#define SFH_MAX_HN 32

/* One analysed CRI header: its state, the bytes it was read from and the tool version it names. */
typedef struct SfhHn {
    int stat;
    struct SfhHdr *hdr;
    unsigned int size;
    int version;          /* major * 100 + minor */
} SfhHn;

/* a header version as SfhHn.version has it */
#define SFH_VERSION(major, minor) ((major) * 100 + (minor))

/* SFH_AnlyFtrColType and SFH_AnlyFtrFxType: the values the player knows */
#define SFH_COLTYPE_CCS 3           /* the colours need adjusting */
#define SFH_FXTYPE_ALPHFULL 1       /* the lower half of the picture is the alpha of the upper */
#define SFH_FXTYPE_ALPH3_110 3      /* three levels of alpha in the luminance, */
#define SFH_FXTYPE_ALPH3_211 6      /* and the same with other limits */

/* the work area of n handles */
#define SFH_WORK_SIZE(n) ((n) * sizeof(SfhHn) + 8)

void SFH_Init(int maxHn, SfhHn *hns);
void SFH_Finish(void);
SfhHn *SFH_Create(void *hdr, unsigned int size);
void SFH_Destroy(SfhHn *hn);
int SFH_IsSfdHeader(SfhHn *hn, int *ok);
int SFH_IsExistStmId(SfhHn *hn, unsigned char id, int *exist);
int SFH_IsEffFtrInf(SfhHn *hn, unsigned char id, int *avail);
int SFH_AnlyHdrToolVer(SfhHn *hn, int *major, int *minor);
int SFH_AnlyHdrSiz(SfhHn *hn, int *value);
int SFH_AnlyPackType(SfhHn *hn, int *value);
int SFH_AnlyPketSizLen(SfhHn *hn, int *value);
int SFH_AnlyPackSiz(SfhHn *hn, int *value);
int SFH_AnlyNumElemTot(SfhHn *hn, int *value);
int SFH_AnlyNumElemAud(SfhHn *hn, int *value);
int SFH_AnlyNumElemVid(SfhHn *hn, int *value);
int SFH_AnlyNumElemPrv(SfhHn *hn, int *value);
int SFH_AnlyByteRate(SfhHn *hn, int *value);
int SFH_AnlyMaxPlyLenAud(SfhHn *hn, int *value);
int SFH_AnlyMaxPlyLenVid(SfhHn *hn, int *value);
int SFH_AnlyMaxFrmNum(SfhHn *hn, int *value);
int SFH_AnlyElemCodecAud(SfhHn *hn, unsigned char id, int *value);
int SFH_AnlyElemLayer(SfhHn *hn, unsigned char id, int *value);
int SFH_AnlyElemChNum(SfhHn *hn, unsigned char id, int *value);
int SFH_AnlyElemSmpHz(SfhHn *hn, unsigned char id, int *value);
int SFH_AnlyElemCodecVid(SfhHn *hn, unsigned char id, int *value);
int SFH_AnlyElemBitRate(SfhHn *hn, unsigned char id, int *value);
int SFH_AnlyElemPicSz(SfhHn *hn, unsigned char id, int *width, int *height);
int SFH_AnlyElemPicRate(SfhHn *hn, unsigned char id, int *value);
int SFH_AnlyFtrColType(SfhHn *hn, unsigned char id, int *value);
int SFH_AnlyFtrPicType(SfhHn *hn, unsigned char id, int *value);
int SFH_AnlyFtrFixFlg(SfhHn *hn, unsigned char id, int *value);
int SFH_AnlyFtrShcFixFlg(SfhHn *hn, unsigned char id, int *value);
int SFH_AnlyFtrExpand(SfhHn *hn, unsigned char id, int *value);
int SFH_AnlyFtrGopN(SfhHn *hn, unsigned char id, int *value);
int SFH_AnlyFtrGopM(SfhHn *hn, unsigned char id, int *value);
int SFH_AnlyFtrFxType(SfhHn *hn, unsigned char id, int *value);

#endif
