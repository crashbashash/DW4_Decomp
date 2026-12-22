#ifndef DW4_GAME_NDMW_BENDMWSAVEINTFCOMMDLCTRL_H
#define DW4_GAME_NDMW_BENDMWSAVEINTFCOMMDLCTRL_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beSaveIntfComMdlDataList.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* 40 bytes */
class beNDMWSaveIntfComMdlCtrl : public beBaseInfoData {
public:
    beMessenger *_messenger;                       /* +16 */
    igSmartPointer<beSaveIntfComMdlDataList> _openDataList; /* +20 */
    igSmartPointer<beSaveIntfComMdlDataList> _closeDataList; /* +24 */
    igVec3f _pos;                                  /* +28 */
    IG_OBJECT_DEFINE(beNDMWSaveIntfComMdlCtrl)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_messenger;
    static igMetaField *k_openDataList;
    static igMetaField *k_closeDataList;
    static igMetaField *k_pos;
};
}
}

#endif
