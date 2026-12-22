#ifndef DW4_GAME_NDMW_BENDMWMDLPEBASEINFOWORK_H
#define DW4_GAME_NDMW_BENDMWMDLPEBASEINFOWORK_H

#include "dw4/game/beModelCtrlInfoWork.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* A running player or enemy: its states with their times, and what they add to its values or take off. 276 bytes. */
class beNDMWMdlPEBaseInfoWork : public beModelCtrlInfoWork {
public:
    bool _isPlayer;                                /* +236 */
    char _pad237[3];
    igSmartPointer<igIntList> _dispRamNoList;      /* +240 */
    igSmartPointer<igIntList> _dispPosNoList;      /* +244 */
    igSmartPointer<igIntList> _timerList;          /* +248 */
    igSmartPointer<igBoolList> _isFirstList;       /* +252 */
    int _poisonDamage;                             /* +256 */
    int _poisonEndurance;                          /* +260 */
    igSmartPointer<igIntList> _downDataList;       /* +264 */
    igSmartPointer<igIntList> _upDataList;         /* +268 */
    beMessenger *_messenger;                       /* +272 */
    IG_OBJECT_DEFINE(beNDMWMdlPEBaseInfoWork)
    static igMetaField *k_isPlayer;
    static igMetaField *k_dispRamNoList;
    static igMetaField *k_dispPosNoList;
    static igMetaField *k_timerList;
    static igMetaField *k_isFirstList;
    static igMetaField *k_poisonDamage;
    static igMetaField *k_poisonEndurance;
    static igMetaField *k_downDataList;
    static igMetaField *k_upDataList;
    static igMetaField *k_messenger;
    virtual void userRelease();
    bool isPoisoned();
    void curePoison(beBaseInfoRam *ram);
};
}
}

#endif
