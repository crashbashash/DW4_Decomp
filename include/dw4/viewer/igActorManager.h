#ifndef DW4_VIEWER_IGACTORMANAGER_H
#define DW4_VIEWER_IGACTORMANAGER_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/attrs/igViewportAttr.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igPointerList.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igActorList.h"
#include "dw4/scenegraph/igAppearanceList.h"
#include "dw4/scenegraph/igNodeList.h"
#include "dw4/viewer/igActorManagerParams.h"
#include "dw4/viewer/igViewerSceneInfoManager.h"

namespace Gap {
namespace Viewer {
/* The figures of the loaded files. In this build its update does nothing. 56 bytes. */
class igActorManager : public igInfoManager {
public:
    igSmartPointer<igAppearanceList> _skelOnlys;   /* +16 */
    igSmartPointer<igNodeList> _skelAndSkins;      /* +20 */
    igSmartPointer<igActorList> _actors;           /* +24 */
    igSmartPointer<igActorManagerParams> _params;  /* +28 */
    igSmartPointer<igPointerList> _travFuncs;      /* +32 */
    igSmartPointer<igMetaObjectList> _actorMetas;  /* +36 */
    igSmartPointer<igViewportAttr> _viewport;      /* +40 */
    igSmartPointer<igViewportAttr> _skelViewport;  /* +44 */
    igSmartPointer<igViewerSceneInfoManager> _vsim; /* +48 */
    igSmartPointer<igObjectList> _references;      /* +52 */
    IG_OBJECT_DEFINE(igActorManager)
    static igMetaField *k_skelOnlys;
    static igMetaField *k_skelAndSkins;
    static igMetaField *k_actors;
    static igMetaField *k_params;
    static igMetaField *k_travFuncs;
    static igMetaField *k_actorMetas;
    static igMetaField *k_viewport;
    static igMetaField *k_skelViewport;
    static igMetaField *k_vsim;
    static igMetaField *k_references;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
    void addUniqueActor(igActor *actor);
};
}
}

#endif
