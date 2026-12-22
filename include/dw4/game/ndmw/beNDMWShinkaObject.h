#ifndef DW4_GAME_NDMW_BENDMWSHINKAOBJECT_H
#define DW4_GAME_NDMW_BENDMWSHINKAOBJECT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* One Digimon a player has been: its level, its values and its skill with each kind of weapon. 84 bytes. */
class beNDMWShinkaObject : public igObject {
public:
    int _id;                                       /* +8 */
    igStringRef _name;                             /* +12 */
    int _level;                                    /* +16 */
    int _hpMax;                                    /* +20 */
    int _mpMax;                                    /* +24 */
    int _tsuyosa;                                  /* +28 */
    int _mamori;                                   /* +32 */
    int _kashikosa;                                /* +36 */
    int _seishin;                                  /* +40 */
    int _subayasa;                                 /* +44 */
    int _blunt;                                    /* +48 */
    int _slash;                                    /* +52 */
    int _stab;                                     /* +56 */
    int _bash;                                     /* +60 */
    int _shot;                                     /* +64 */
    int _crush;                                    /* +68 */
    int _blast;                                    /* +72 */
    int _heal;                                     /* +76 */
    int _force;                                    /* +80 */
    IG_OBJECT_DEFINE(beNDMWShinkaObject)
private:
    static igMetaField *k_id;
public:
    static igMetaField *k_name;
    static igMetaField *k_level;
    static igMetaField *k_hpMax;
    static igMetaField *k_mpMax;
    static igMetaField *k_tsuyosa;
    static igMetaField *k_mamori;
    static igMetaField *k_kashikosa;
    static igMetaField *k_seishin;
    static igMetaField *k_subayasa;
    static igMetaField *k_blunt;
    static igMetaField *k_slash;
    static igMetaField *k_stab;
    static igMetaField *k_bash;
    static igMetaField *k_shot;
    static igMetaField *k_crush;
    static igMetaField *k_blast;
    static igMetaField *k_heal;
    static igMetaField *k_force;
    void load(beNDMWGameRam *gameRam, int playerNo, int form);
    inline void setName(const char *nameParam) { _name = nameParam; }
};
}
}

#endif
