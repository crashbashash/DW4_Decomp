/* CRI SKG: the three 16-bit ADX decryption keys derived from a key string, and the SKG error callback;
 * src/cri/skg.c. */
#ifndef DW4_CRI_SKG_H
#define DW4_CRI_SKG_H

#ifdef __cplusplus
extern "C" {
#endif

#define SKG_TBL_NUM 1024
/* Where in the table each key starts, and the entry that weighs character 0. */
#define SKG_KEY0_START 256
#define SKG_KEY1_START 512
#define SKG_KEY2_START 768
#define SKG_CHAR 128
#define SKG_DEF_KEY_LEN 6

typedef void (*SkgErrFunc)(void *obj, int code);

extern const short skg_tbl[SKG_TBL_NUM];

int SKG_NopFunc(void);
int SKG_EntryErrFunc(SkgErrFunc func, void *obj);
int SKG_CallErrFunc(int code);
int SKG_Init(void);
int SKG_Finish(void);
int SKG_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2);
int SKG_GetDefKey(unsigned short *seed, unsigned short *mul, unsigned short *add);
int SKG_GetNextKey(unsigned short *seed, unsigned short *mul, unsigned short *add);

#ifdef __cplusplus
}
#endif

#endif
