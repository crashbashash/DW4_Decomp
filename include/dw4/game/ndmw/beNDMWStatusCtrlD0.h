#ifndef DW4_GAME_NDMW_BENDMWSTATUSCTRLD0_H
#define DW4_GAME_NDMW_BENDMWSTATUSCTRLD0_H

#include "dw4/game/ndmw/beNDMWListCtrl.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* The devices in the folder or in the bank, to choose from. Kinds that are not asked for are grey. 116 bytes. */
class beNDMWStatusCtrlD0 : public beNDMWListCtrl {
public:
    bool _isBankFolder;                            /* +96 */
    char _pad97[3];
    igSmartPointer<igIntList> _kindList;           /* +100 */
    int _isAbType;                                 /* +104 */
    bool _isEquipDisable;                          /* +108 */
    bool _isUnknownEnable;                         /* +109 */
    bool _isUnknownDisable;                        /* +110 */
    bool _isAutoClose;                             /* +111 */
    igSmartPointer<igBoolList> _decideList;        /* +112 */
    IG_OBJECT_DEFINE(beNDMWStatusCtrlD0)
private:
    static igMetaField *k_isBankFolder;
public:
    static igMetaField *k_kindList;
    static igMetaField *k_isAbType;
    static igMetaField *k_isEquipDisable;
    static igMetaField *k_isUnknownEnable;
    static igMetaField *k_isUnknownDisable;
    static igMetaField *k_isAutoClose;
    static igMetaField *k_decideList;
    virtual void update();
    void refreshText(int refreshRows, int refreshDescription);
    int updatePageCount();
    int getSelectedIndex();
};
}
}

#endif
