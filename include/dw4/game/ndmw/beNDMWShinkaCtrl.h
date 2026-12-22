#ifndef DW4_GAME_NDMW_BENDMWSHINKACTRL_H
#define DW4_GAME_NDMW_BENDMWSHINKACTRL_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beDataBase.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/ndmw/beNDMWShinkaObjectList.h"

namespace Gap {
namespace Bec {
/* The Digimon a player has been, with the values he has as each. 32 bytes. */
class beNDMWShinkaCtrl : public igObject {
public:
    beMessenger *_messenger;                       /* +8 */
    beNDMWGameRam *_gameRam;                       /* +12 */
    int _playerNo;                                 /* +16 */
    igSmartPointer<beDataObjList> _playerParameter; /* +20 */
    igSmartPointer<beDataBase> _dBShinka;          /* +24 */
    igSmartPointer<beNDMWShinkaObjectList> _list;  /* +28 */
    IG_OBJECT_DEFINE(beNDMWShinkaCtrl)
private:
    static igMetaField *k_messenger;
public:
    static igMetaField *k_gameRam;
    static igMetaField *k_playerNo;
    static igMetaField *k_playerParameter;
    static igMetaField *k_dBShinka;
    static igMetaField *k_list;
    void setup(igInsightCore *insight, int playerNo);
private:
    void buildFormList();
};
}
}

#endif
