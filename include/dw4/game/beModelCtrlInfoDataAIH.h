#ifndef DW4_GAME_BEMODELCTRLINFODATAAIH_H
#define DW4_GAME_BEMODELCTRLINFODATAAIH_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* How a homing bullet follows its target: when it turns, how far and how often. 44 bytes. */
class beModelCtrlInfoDataAIH : public beBaseInfoData {
public:
    bool _isXHoming;                               /* +16 */
    bool _isYHoming;                               /* +17 */
    char _pad18[2];
    float _firstFrame;                             /* +20 */
    float _secondFrame;                            /* +24 */
    float _areaSquare;                             /* +28 */
    float _limitRotX;                              /* +32 */
    float _limitRotY;                              /* +36 */
    int _limitCount;                               /* +40 */
    IG_OBJECT_DEFINE(beModelCtrlInfoDataAIH)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_isXHoming;
    static igMetaField *k_isYHoming;
    static igMetaField *k_firstFrame;
    static igMetaField *k_secondFrame;
    static igMetaField *k_areaSquare;
    static igMetaField *k_limitRotX;
    static igMetaField *k_limitRotY;
    static igMetaField *k_limitCount;
};
}
}

#endif
