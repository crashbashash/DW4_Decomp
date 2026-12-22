#ifndef DW4_GAME_BENUMBERCTRLINFORAM_H
#define DW4_GAME_BENUMBERCTRLINFORAM_H

#include "dw4/game/beBaseInfoRam.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beNumVerDataList.h"
#include "dw4/game/beNumberCtrlInfoWork.h"
#include "dw4/scenegraph/igGeometry.h"

namespace Gap {
namespace Bec {
/* One number: its digits, how it is filled up, and where the digits lie in the font image. 68 bytes. */
class beNumberCtrlInfoRam : public beBaseInfoRam {
public:
    igSmartPointer<igGeometry> _geometry;          /* +44 */
    float _offsetNext;                             /* +48 */
    int _maxValue;                                 /* +52 */
    int _mode;                                     /* +56 */
    igSmartPointer<beNumVerDataList> _numList;     /* +60 */
    igSmartPointer<beNumberCtrlInfoWork> _work;    /* +64 */
    IG_OBJECT_DEFINE(beNumberCtrlInfoRam)
    static igMetaField *k_geometry;
    static igMetaField *k_offsetNext;
    static igMetaField *k_maxValue;
    static igMetaField *k_mode;
    static igMetaField *k_numList;
    static igMetaField *k_work;
};
}
}

#endif
