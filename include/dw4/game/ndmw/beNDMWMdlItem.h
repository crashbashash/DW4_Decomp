#ifndef DW4_GAME_NDMW_BENDMWMDLITEM_H
#define DW4_GAME_NDMW_BENDMWMDLITEM_H

#include "dw4/game/beModelCtrl.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* Things that lie in a stage: shows their names, and gives them to whoever takes them or walks over them.
 * 52 bytes. */
class beNDMWMdlItem : public beModelCtrl {
public:
    igViewerSceneInfoManager *_viewerSIManager;    /* +44 */
    igSmartPointer<igObjectList> _lockRamList;     /* +48 */
    IG_OBJECT_DEFINE(beNDMWMdlItem)
    static igMetaField *k_viewerSIManager;
    static igMetaField *k_lockRamList;
    virtual void begin();
    virtual void prepare();
    virtual bool isKind(const char *kind);
    virtual void onGenerate(beBaseInfoRam *ram);
    virtual void registerReceiver(beBaseInfoRam *ram);
    virtual void updateControl(beBaseInfoRam *ram);
    virtual void onErase(beBaseInfoRam *ram);
    virtual void onSequenceChange(beBaseInfoRam *ram);
    virtual void onAction1(beBaseInfoRam *ram);
private:
    void playPickupEffect(int recNo, int playerNo);
};
}
}

#endif
