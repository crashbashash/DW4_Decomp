#ifndef DW4_GAME_BEFILELISTINFOMANAGER_H
#define DW4_GAME_BEFILELISTINFOMANAGER_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igDirectoryList.h"
#include "dw4/core/igInfoList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRefList.h"

namespace Gap {
namespace Bec {
/* Loads a stage: shows the loading scene, reads the files and hands everything in them to its managers, then runs
 * the first scripts. 64 bytes. */
class beFileListInfoManager : public igInfoManager {
public:
    beSystem *_system;                             /* +16 */
    beMessenger *_messenger;                       /* +20 */
    igViewerSceneInfoManager *_sceneInfoManager;   /* +24 */
    bool _isReadOnetime;                           /* +28 */
    char _pad29[3];
    int _onetimeCount;                             /* +32 */
    igSmartPointer<igStringRefList> _fnames;       /* +36 */
    igSmartPointer<igInfoList> _infoList;          /* +40 */
    igSmartPointer<igDirectoryList> _dirList;      /* +44 */
    igSmartPointer<igInfoList> _readInfoList;      /* +48 */
    igSmartPointer<igInfoList> _importantInfoList; /* +52 */
    int _loaded;                                   /* +56 */
    int _proc;                                     /* +60 */
    IG_OBJECT_DEFINE(beFileListInfoManager)
    static igMetaField *k_system;
    static igMetaField *k_messenger;
    static igMetaField *k_sceneInfoManager;
    static igMetaField *k_isReadOnetime;
    static igMetaField *k_onetimeCount;
    static igMetaField *k_fnames;
    static igMetaField *k_infoList;
    static igMetaField *k_dirList;
    static igMetaField *k_readInfoList;
    static igMetaField *k_importantInfoList;
    static igMetaField *k_loaded;
    static igMetaField *k_proc;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
    bool addReadInfos();
    bool loadNextFile(igStringRefList *fileNames);
};
}
}

#endif
