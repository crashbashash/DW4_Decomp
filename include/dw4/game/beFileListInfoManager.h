#ifndef DW4_BEFILELISTINFOMANAGER_H
#define DW4_BEFILELISTINFOMANAGER_H

struct beFileListInfoManager;
struct igMetaObject;
struct igStringRefList;

#ifdef __cplusplus
extern "C" {
#endif

int beFileListInfoManager_AddReadInfos(struct beFileListInfoManager *self);
unsigned char beFileListInfoManager_LoadNextFile(struct beFileListInfoManager *self, struct igStringRefList *fileNames);


#ifdef __cplusplus
}
#endif

#endif
