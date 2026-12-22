#ifndef DW4_GAME_NDMW_BENDMWPANELOBJECTSTAT_H
#define DW4_GAME_NDMW_BENDMWPANELOBJECTSTAT_H

#include "dw4/game/ndmw/beNDMWPanelObject.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRefList.h"
#include "dw4/game/ndmw/beNDMWMdlPlayerInfoWork.h"

namespace Gap {
namespace Bec {
/* The quick list that shows which states a player is in while their time runs. 72 bytes. */
class beNDMWPanelObjectStat : public beNDMWPanelObject {
public:
    igSmartPointer<igStringRefList> _listFolder;   /* +60 */
    igSmartPointer<igIntList> _listColor;          /* +64 */
    igSmartPointer<beNDMWMdlPlayerInfoWork> _playerWork; /* +68 */
    IG_OBJECT_DEFINE(beNDMWPanelObjectStat)
    static igMetaField *k_page;
    static igMetaField *k_listFolder;
    static igMetaField *k_listColor;
    static igMetaField *k_playerWork;
    virtual void refresh();
    virtual void fire(const char **label, long long *wait);
    inline virtual void clean() { _playerDataList = 0; _playerWork = 0; _listFolder->removeAll(); _listColor->removeAll(); }
};
}
}

#endif
