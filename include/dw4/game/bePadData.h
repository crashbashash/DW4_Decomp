#ifndef DW4_GAME_BEPADDATA_H
#define DW4_GAME_BEPADDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec2f.h"

namespace Gap {
namespace Bec {
/* One player's controller: the buttons and sticks held, just pressed, and repeating while held. 104 bytes. */
class bePadData : public igObject {
public:
    bool _isConnect;                               /* +8 */
    char _pad9[3];
    igVec2f _LStick;                               /* +12 */
    igVec2f _RStick;                               /* +20 */
    int _lTrg;                                     /* +28 */
    int _lRpt;                                     /* +32 */
    int _lStk;                                     /* +36 */
    int _lLast;                                    /* +40 */
    int _lTime;                                    /* +44 */
    int _rTrg;                                     /* +48 */
    int _rRpt;                                     /* +52 */
    int _rStk;                                     /* +56 */
    int _rLast;                                    /* +60 */
    int _rTime;                                    /* +64 */
    int _button;                                   /* +68 */
    int _trigger;                                  /* +72 */
    int _repeat;                                   /* +76 */
    int _last;                                     /* +80 */
    int _rptime;                                   /* +84 */
    float _enaLen;                                 /* +88 */
    float _adAngle;                                /* +92 */
    int _1sttime;                                  /* +96 */
    int _2ndtime;                                  /* +100 */
    IG_OBJECT_DEFINE(bePadData)
    inline bool getIsConnect() const { return _isConnect; }
private:
    static igMetaField *k_isConnect;
public:
    static igMetaField *k_LStick;
    static igMetaField *k_RStick;
    static igMetaField *k_lTrg;
    static igMetaField *k_lRpt;
    static igMetaField *k_lStk;
    static igMetaField *k_lLast;
    static igMetaField *k_lTime;
    static igMetaField *k_rTrg;
    static igMetaField *k_rRpt;
    static igMetaField *k_rStk;
    static igMetaField *k_rLast;
    static igMetaField *k_rTime;
    static igMetaField *k_button;
    static igMetaField *k_trigger;
    static igMetaField *k_repeat;
    static igMetaField *k_last;
    static igMetaField *k_rptime;
    static igMetaField *k_enaLen;
    static igMetaField *k_adAngle;
    static igMetaField *k_1sttime;
    static igMetaField *k_2ndtime;
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
private:
    void getStickDirections(int *directions, igVec2f stick);
public:
    void updateButtons(int buttons);
    void updateLeftStick(igVec2f stick);
    void updateRightStick(igVec2f stick);
};
}
}

#endif
