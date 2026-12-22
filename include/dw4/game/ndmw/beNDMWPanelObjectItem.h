#ifndef DW4_GAME_NDMW_BENDMWPANELOBJECTITEM_H
#define DW4_GAME_NDMW_BENDMWPANELOBJECTITEM_H

#include "dw4/game/ndmw/beNDMWPanelObject.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* The quick list of disks. 68 bytes. */
class beNDMWPanelObjectItem : public beNDMWPanelObject {
public:
    igSmartPointer<igObjectList> _listFolder;      /* +60 */
    igSmartPointer<igIntList> _listColor;          /* +64 */
    IG_OBJECT_DEFINE(beNDMWPanelObjectItem)
    static igMetaField *k_page;
    static igMetaField *k_listFolder;
    static igMetaField *k_listColor;
    virtual void refresh();
    virtual void fire(const char **label, long long *wait);
    inline virtual void clean() { _playerDataList = 0; _listFolder->removeAll(); _listColor->removeAll(); }
};
}
}

#endif
