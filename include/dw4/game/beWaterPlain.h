#ifndef DW4_GAME_BEWATERPLAIN_H
#define DW4_GAME_BEWATERPLAIN_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

class igVec3f;

namespace Gap {
namespace Bec {
/* Moves the surface of the water: figures and splashes make waves in it. 32 bytes. */
class beWaterPlain : public beBaseInfoManager {
public:
    enum Message { MAKEWAVE };
    IG_OBJECT_DEFINE(beWaterPlain)
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
public:
    bool isBoxVisible(const igVec3f &boxMin, const igVec3f &boxMax);
    void stepWaves(beWaterPlainInfoRam *ram, igFloatList *heights, igFloatList *previousHeights);
    void setHeightAtCell(beWaterPlainInfoRam *ram, igFloatList *heights, int width, int index, float height);
    void splash(beWaterPlainInfoRam *ram, igFloatList *heights, const float *point, float amount);
    bool isPointInWater(beWaterPlainInfoRam *ram, float *point);
    void simulate(beWaterPlainInfoRam *ram);
    void flatten(beWaterPlainInfoRam *ram);
};
}
}

#endif
