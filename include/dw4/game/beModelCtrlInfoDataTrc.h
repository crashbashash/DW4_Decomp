#ifndef DW4_GAME_BEMODELCTRLINFODATATRC_H
#define DW4_GAME_BEMODELCTRLINFODATATRC_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igTransformRecorder.h"

namespace Gap {
namespace Bec {
/* The recorded movement of a part of a model, which another model can follow. 20 bytes. */
class beModelCtrlInfoDataTrc : public beBaseInfoData {
public:
    igSmartPointer<igTransformRecorder> _recorderNode; /* +16 */
    IG_OBJECT_DEFINE(beModelCtrlInfoDataTrc)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_recorderNode;
};
}
}

#endif
