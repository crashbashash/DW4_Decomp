#ifndef DW4_GAME_NDMW_BENDMWMDLPLAYERINFOWORK_H
#define DW4_GAME_NDMW_BENDMWMDLPLAYERINFOWORK_H

#include "dw4/game/ndmw/beNDMWMdlPEBaseInfoWork.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* A running player: what the special attacks have seen of the stick and buttons so far. 304 bytes. */
class beNDMWMdlPlayerInfoWork : public beNDMWMdlPEBaseInfoWork {
public:
    igSmartPointer<igIntList> _turnAtkTimer;       /* +276 */
    int _bodyAtkSt0;                               /* +280 */
    int _bodyAtkPad;                               /* +284 */
    float _bodyAtkTimer;                           /* +288 */
    bool _isPanel;                                 /* +292 */
    bool _isMainLobby;                             /* +293 */
    char _pad294[2];
    int _wCheckSt;                                 /* +296 */
    int _wCheckMode;                               /* +300 */
    IG_OBJECT_DEFINE(beNDMWMdlPlayerInfoWork)
    static igMetaField *k_turnAtkTimer;
    static igMetaField *k_bodyAtkSt0;
    static igMetaField *k_bodyAtkPad;
    static igMetaField *k_bodyAtkTimer;
    static igMetaField *k_isPanel;
    static igMetaField *k_isMainLobby;
    static igMetaField *k_wCheckSt;
    static igMetaField *k_wCheckMode;
};
}
}

#endif
