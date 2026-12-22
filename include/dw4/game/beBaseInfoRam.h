#ifndef DW4_BEBASEINFORAM_H
#define DW4_BEBASEINFORAM_H

struct beBaseInfoRam;
struct CallbackArray;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

float beBaseInfoRam_GetTimerFrameDelta(struct beBaseInfoRam *self, const char *name);
unsigned char beBaseInfoRam_HasTimer(struct beBaseInfoRam *self, const char *name);
unsigned char beBaseInfoRam_IsTimerExpired(struct beBaseInfoRam *self, const char *name);
void beBaseInfoRam_RemoveAllTimers(struct beBaseInfoRam *self);
void beBaseInfoRam_RemoveTimer(struct beBaseInfoRam *self, const char *name);
void beBaseInfoRam_SetAllTimerScales(struct beBaseInfoRam *self, float scale);
void beBaseInfoRam_StartTimer(struct beBaseInfoRam *self, const char *name, long long endTime);


#ifdef __cplusplus
}
#endif

#endif
