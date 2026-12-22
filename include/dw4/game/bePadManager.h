#ifndef DW4_BEPADMANAGER_H
#define DW4_BEPADMANAGER_H

struct bePadData;
struct bePadManager;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

struct bePadData *bePadManager_GetPadForPlayer(struct bePadManager *self, int player);


#ifdef __cplusplus
}
#endif

#endif
