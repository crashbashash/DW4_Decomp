#ifndef DW4_GAME_BESYSTEM_H
#define DW4_GAME_BESYSTEM_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igInfoList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igStringRefList.h"
#include "dw4/datapump/igRandomNumber.h"
#include "dw4/scenegraph/igGroup.h"

namespace Gap {
namespace Bec {
/* The game's clock and frame time, the random numbers, and the change from one stage to the next. 104 bytes. */
class beSystem : public igInfoManager {
public:
    bool _isShutDown;                              /* +16 */
    char _pad17[7];
    long long _svWorldTimeL;                       /* +24 */
    long long _frameTimeL;                         /* +32 */
    float _frameTimeF;                             /* +40 */
    bool _isActive;                                /* +44 */
    bool _isFirstTime;                             /* +45 */
    bool _isFrameSkip;                             /* +46 */
    char _pad47[1];
    igSmartPointer<igRandomNumber> _random;        /* +48 */
    igSmartPointer<igStringRefList> _readFileList; /* +52 */
    igStringRef _stageName;                        /* +56 */
    igStringRef _nextStage;                        /* +60 */
    bool _isStageLoop;                             /* +64 */
    char _pad65[3];
    igSmartPointer<igDirectory> _bootDirectory;    /* +68 */
    igSmartPointer<igStringObj> _globalStrObj;     /* +72 */
    igSmartPointer<igInfoList> _discErrInfos;      /* +76 */
    igSmartPointer<igGroup> _viewerScene;          /* +80 */
    int _dvdStat;                                  /* +84 */
    int _execDvdErr;                               /* +88 */
    bool _isDvdErr;                                /* +92 */
    bool _isNowFreeze;                             /* +93 */
    bool _isNowPadEnable;                          /* +94 */
    bool _isResetEnable;                           /* +95 */
    bool _isResetNow;                              /* +96 */
    bool _isResetLast;                             /* +97 */
    bool _isResetRelease;                          /* +98 */
    bool _isSResetEnable;                          /* +99 */
    char _pad100[4];
    IG_OBJECT_DEFINE(beSystem)
    static igMetaField *k_isShutDown;
    static igMetaField *k_svWorldTimeL;
    static igMetaField *k_frameTimeL;
    static igMetaField *k_frameTimeF;
    static igMetaField *k_isActive;
    static igMetaField *k_isFirstTime;
    static igMetaField *k_isFrameSkip;
    static igMetaField *k_random;
    static igMetaField *k_readFileList;
    static igMetaField *k_stageName;
    static igMetaField *k_nextStage;
    static igMetaField *k_isStageLoop;
    static igMetaField *k_bootDirectory;
    static igMetaField *k_globalStrObj;
    static igMetaField *k_discErrInfos;
    static igMetaField *k_viewerScene;
    static igMetaField *k_dvdStat;
    static igMetaField *k_execDvdErr;
    static igMetaField *k_isDvdErr;
    static igMetaField *k_isNowFreeze;
    static igMetaField *k_isNowPadEnable;
    static igMetaField *k_isResetEnable;
    static igMetaField *k_isResetNow;
    static igMetaField *k_isResetLast;
    static igMetaField *k_isResetRelease;
    static igMetaField *k_isSResetEnable;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
    bool isRunning();
    inline void setStageName(const char *stageNameParam) { _stageName = stageNameParam; }
};
}
}

#endif
