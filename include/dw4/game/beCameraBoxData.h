#ifndef DW4_GAME_BECAMERABOXDATA_H
#define DW4_GAME_BECAMERABOXDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igGeometryList.h"
#include "dw4/scenegraph/igSwitch.h"
#include "dw4/scenegraph/igTransformList.h"

namespace Gap {
namespace Bec {
/* The camera of a stage that follows the players: which view belongs to which part of the stage. 28 bytes. */
class beCameraBoxData : public igObject {
public:
    igSmartPointer<igSwitch> _switch;              /* +8 */
    igSmartPointer<igGeometryList> _geometryList;  /* +12 */
    igSmartPointer<igTransformList> _transformList; /* +16 */
    igSmartPointer<igTransformList> _eyePosList;   /* +20 */
    igSmartPointer<igTransformList> _intPosList;   /* +24 */
    IG_OBJECT_DEFINE(beCameraBoxData)
private:
    static igMetaField *k_switch;
public:
    static igMetaField *k_geometryList;
    static igMetaField *k_transformList;
    static igMetaField *k_eyePosList;
    static igMetaField *k_intPosList;
};
}
}

#endif
