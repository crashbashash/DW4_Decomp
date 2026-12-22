#ifndef DW4_GAME_NDMW_BENDMWPANELWAZAINFOWORK_H
#define DW4_GAME_NDMW_BENDMWPANELWAZAINFOWORK_H

#include "dw4/core/igObject.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igStringRefList.h"
#include "dw4/game/ndmw/beNDMWMdlPlayerInfoWork.h"
#include "dw4/game/ndmw/beNDMWPanelObjectItem.h"
#include "dw4/game/ndmw/beNDMWPanelObjectStat.h"
#include "dw4/game/ndmw/beNDMWPanelObjectWaza.h"

namespace Gap {
namespace Bec {
/* One player's three lists, and which is open. 48 bytes. */
class beNDMWPanelWazaInfoWork : public igObject {
public:
    int _page;                                     /* +8 */
    bool _isWindowGenerate;                        /* +12 */
    bool _isCursorGenerate;                        /* +13 */
    char _pad14[2];
    igSmartPointer<beNDMWPanelObjectWaza> _panelWaza; /* +16 */
    igSmartPointer<beNDMWPanelObjectItem> _panelItem; /* +20 */
    igSmartPointer<beNDMWPanelObjectStat> _panelStat; /* +24 */
    bool _retIsFire;                               /* +28 */
    char _pad29[3];
    igStringRef _retWazaLabel;                     /* +32 */
    igSmartPointer<beNDMWMdlPlayerInfoWork> _playerWork; /* +36 */
    igSmartPointer<igStringRefList> _textSetList;  /* +40 */
    igSmartPointer<igIntList> _textColorList;      /* +44 */
    IG_OBJECT_DEFINE(beNDMWPanelWazaInfoWork)
private:
    static igMetaField *k_page;
public:
    static igMetaField *k_isWindowGenerate;
    static igMetaField *k_isCursorGenerate;
    static igMetaField *k_panelWaza;
    static igMetaField *k_panelItem;
    static igMetaField *k_panelStat;
    static igMetaField *k_retIsFire;
    static igMetaField *k_retWazaLabel;
    static igMetaField *k_playerWork;
    static igMetaField *k_textSetList;
    static igMetaField *k_textColorList;
    inline virtual void userInstantiate(bool fromPersistentObject) {
        igObject::userInstantiate(fromPersistentObject);
        _textSetList->setCapacity(48);
        _textSetList->setCount(48);
        _textSetList->setAll(igStringRef());
        _textColorList->setCapacity(48);
        _textColorList->setCount(48);
        _textColorList->setAll(-1);
    }
    inline virtual void clean() {
        _retIsFire = 0;
        _retWazaLabel = (const char *)0;
        _playerWork = 0;
        clearText();
        _panelWaza->clean();
        _panelItem->clean();
        _panelStat->clean();
    }
    inline void clearText() { getTextSetList()->setAll(igStringRef((const char *)0)); getTextColorList()->setAll(-1); }
    inline igIntList *getTextColorList() { return _textColorList; }
    inline igStringRefList *getTextSetList() { return _textSetList; }
};
}
}

#endif
