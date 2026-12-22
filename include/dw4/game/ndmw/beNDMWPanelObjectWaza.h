#ifndef DW4_GAME_NDMW_BENDMWPANELOBJECTWAZA_H
#define DW4_GAME_NDMW_BENDMWPANELOBJECTWAZA_H

#include "dw4/game/ndmw/beNDMWPanelObject.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* The quick list of techniques. 68 bytes. */
class beNDMWPanelObjectWaza : public beNDMWPanelObject {
public:
    igSmartPointer<igObjectList> _listFolder;      /* +60 */
    igSmartPointer<igIntList> _listColor;          /* +64 */
    IG_OBJECT_DEFINE(beNDMWPanelObjectWaza)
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
