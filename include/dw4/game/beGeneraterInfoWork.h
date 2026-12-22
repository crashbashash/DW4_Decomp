#ifndef DW4_GAME_BEGENERATERINFOWORK_H
#define DW4_GAME_BEGENERATERINFOWORK_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beBaseInfoRamList.h"

namespace Gap {
namespace Bec {
/* A group that has started: the enemies that live and how many are still to come. The number follows how many
 * players there are. 40 bytes. */
class beGeneraterInfoWork : public igObject {
public:
    bool _isSystemFreeze;                          /* +8 */
    bool _isFreeze;                                /* +9 */
    char _pad10[2];
    int _playerCount;                              /* +12 */
    int _nokoriKazu;                               /* +16 */
    igSmartPointer<beBaseInfoRamList> _enemyRamList; /* +20 */
    int _genePoint;                                /* +24 */
    igStringRef _geneEnemyName;                    /* +28 */
    int _geneEnemyRecNo;                           /* +32 */
    int _geneEnemyMHp;                             /* +36 */
    IG_OBJECT_DEFINE(beGeneraterInfoWork)
private:
    static igMetaField *k_isSystemFreeze;
public:
    static igMetaField *k_isFreeze;
    static igMetaField *k_playerCount;
    static igMetaField *k_nokoriKazu;
    static igMetaField *k_enemyRamList;
    static igMetaField *k_genePoint;
    static igMetaField *k_geneEnemyName;
    static igMetaField *k_geneEnemyRecNo;
    static igMetaField *k_geneEnemyMHp;
    inline int getNokoriKazu() const { return _nokoriKazu; }
    inline void setGeneEnemyName(const char *geneEnemyNameParam) { _geneEnemyName = geneEnemyNameParam; }
};
}
}

#endif
