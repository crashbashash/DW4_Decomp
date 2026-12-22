#ifndef DW4_GAME_NDMW_BENDMWAFSSETUP_H
#define DW4_GAME_NDMW_BENDMWAFSSETUP_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igInfoList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igBoxComponent.h"
#include "dw4/gui/igGuiComponent.h"

namespace Gap {
namespace Bec {
/* Opens the archives of the disc when the game starts, then calls for the first stage. 32 bytes. */
class beNDMWAfsSetup : public igInfoManager {
public:
    igSmartPointer<igInfoList> _infoList;          /* +16 */
    igSmartPointer<igBoxComponent> _customMenu;    /* +20 */
    igSmartPointer<igBoxComponent> _subMenu;       /* +24 */
    igSmartPointer<igGuiComponent> _subMenuHolder; /* +28 */
    IG_OBJECT_DEFINE(beNDMWAfsSetup)
    static igMetaField *k_infoList;
    static igMetaField *k_customMenu;
    static igMetaField *k_subMenu;
    static igMetaField *k_subMenuHolder;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
};
}
}

#endif
