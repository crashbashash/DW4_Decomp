#ifndef DW4_GAME_NDMW_BENDMWSTATUSINFOWORK_H
#define DW4_GAME_NDMW_BENDMWSTATUSINFOWORK_H

#include "dw4/core/igObject.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWItemBaseList.h"

namespace Gap {
namespace Bec {
/* What the open screen shows of a player, and what each shop has for sale. 36 bytes. */
class beNDMWStatusInfoWork : public igObject {
public:
    igSmartPointer<igIntList> _parameter;          /* +8 */
    igSmartPointer<igIntList> _preview;            /* +12 */
    igSmartPointer<beNDMWItemBaseList> _weaponSalesList; /* +16 */
    igSmartPointer<beNDMWItemBaseList> _armorSalesList; /* +20 */
    igSmartPointer<beNDMWItemBaseList> _chipSalesList; /* +24 */
    igSmartPointer<beNDMWItemBaseList> _junkSalesList; /* +28 */
    int _junkGift;                                 /* +32 */
    IG_OBJECT_DEFINE(beNDMWStatusInfoWork)
private:
    static igMetaField *k_parameter;
public:
    static igMetaField *k_preview;
    static igMetaField *k_weaponSalesList;
    static igMetaField *k_armorSalesList;
    static igMetaField *k_chipSalesList;
    static igMetaField *k_junkSalesList;
    static igMetaField *k_junkGift;
};
}
}

#endif
