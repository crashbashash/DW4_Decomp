#ifndef DW4_GAME_BEFONTINFODATA_H
#define DW4_GAME_BEFONTINFODATA_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/scenegraph/igAttrSet.h"

namespace Gap {
namespace Bec {
/* 44 bytes */
class beFontInfoData : public beBaseInfoData {
public:
    igSmartPointer<igAttrSet> _attrSet;            /* +16 */
    int _cbitNo;                                   /* +20 */
    int _tbitNo;                                   /* +24 */
    float _width;                                  /* +28 */
    float _height;                                 /* +32 */
    int _align;                                    /* +36 */
    igStringRef _kind;                             /* +40 */
    IG_OBJECT_DEFINE(beFontInfoData)
private:
    static igMetaField *k_attrSet;
public:
    static igMetaField *k_cbitNo;
    static igMetaField *k_tbitNo;
    static igMetaField *k_width;
    static igMetaField *k_height;
    static igMetaField *k_align;
    static igMetaField *k_kind;
};
}
}

#endif
