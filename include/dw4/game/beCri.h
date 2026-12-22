#ifndef DW4_GAME_BECRI_H
#define DW4_GAME_BECRI_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igInfoList.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beCriHandle.h"
#include "dw4/game/beCriHandleList.h"
#include "dw4/game/soundTypes.h"

namespace Gap {
namespace Bec {
/* The game's sound output: has the voices for music, ambience and effects, and reads the archives they come from.
 * 72 bytes. */
class beCri : public igInfoManager {
public:
    beSystem *_system;                             /* +16 */
    int _execDvdErr;                               /* +20 */
    long long _request;                            /* +24 */
    igSmartPointer<beCriHandle> _hdBGM;            /* +32 */
    igSmartPointer<beCriHandle> _hdENV;            /* +36 */
    igSmartPointer<beCriHandleList> _hdSEs;        /* +40 */
    igSmartPointer<igInfoList> _infoList;          /* +44 */
    igSmartPointer<igObjectList> _lsBinObjs;       /* +48 */
    int _baseVolume;                               /* +52 */
    int _sndfVolume;                               /* +56 */
    bool _pauseOnetime;                            /* +60 */
    char _pad61[3];
    CriDataType _dataType;                         /* +64 */
    char _pad68[4];
    IG_OBJECT_DEFINE(beCri)
    static igMetaField *k_system;
    static igMetaField *k_execDvdErr;
    static igMetaField *k_request;
    static igMetaField *k_hdBGM;
    static igMetaField *k_hdENV;
    static igMetaField *k_hdSEs;
    static igMetaField *k_infoList;
    static igMetaField *k_lsBinObjs;
    static igMetaField *k_baseVolume;
    static igMetaField *k_sndfVolume;
    static igMetaField *k_pauseOnetime;
    static igMetaField *k_dataType;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
    bool isTransferDone();
    bool startSfpTransfers();
    int acquireVoice(unsigned char kind, short priority);
    bool freeSfpData(int includeFirst);
    bool transferSfp(beCriSfpData *bank);
    long long playEffect(igObjectList *names, beSoundData *cue);
    long long playStream(igObjectList *names, beSoundData *cue);
    bool isReady(const char *name);
    void createEffectVoices();
    void fadeByID(long long playID, float from, float to, float frames);
    void fadeByName(const char *name, float from, float to, float frames);
    void loadPartition(int partition, const char *path, int fileCount);
    void releaseEffectVoices();
    void releasePartitions();
    void setFreezeAudible(int audible);
    void setFx(const char *name);
    void setSndfVolume(int volume);
    void setupPartitions(int count, igAdxAfsFileList *insideFiles);
    void stopByID(long long playID);
    void stopGroup(int group);
    void stopHandle(beCriHandle *handle);
    void unpauseByName(const char *name);
private:
    static igMetaObject *getAdxFileMeta();
};
}
}

#endif
