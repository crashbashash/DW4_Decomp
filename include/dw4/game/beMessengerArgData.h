#ifndef DW4_GAME_BEMESSENGERARGDATA_H
#define DW4_GAME_BEMESSENGERARGDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igLongList.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igStringRefList.h"
#include "dw4/maths/igMatrix44fList.h"
#include "dw4/maths/igVec3fList.h"

namespace Gap {
namespace Bec {
/* What goes along with a message, and what comes back as its answer. 48 bytes. */
class beMessengerArgData : public igObject {
public:
    bool _isRunCheck;                              /* +8 */
    char _pad9[3];
    igStringRef _debugString;                      /* +12 */
    igSmartPointer<igBoolList> _boolList;          /* +16 */
    igSmartPointer<igIntList> _intList;            /* +20 */
    igSmartPointer<igFloatList> _floatList;        /* +24 */
    igSmartPointer<igLongList> _longList;          /* +28 */
    igSmartPointer<igVec3fList> _vec3fList;        /* +32 */
    igSmartPointer<igMatrix44fList> _matrix44fList; /* +36 */
    igSmartPointer<igObjectList> _objectList;      /* +40 */
    igSmartPointer<igStringRefList> _stringList;   /* +44 */
    IG_OBJECT_DEFINE(beMessengerArgData)
private:
    static igMetaField *k_isRunCheck;
public:
    static igMetaField *k_debugString;
    static igMetaField *k_boolList;
    static igMetaField *k_intList;
    static igMetaField *k_floatList;
    static igMetaField *k_longList;
    static igMetaField *k_vec3fList;
    static igMetaField *k_matrix44fList;
    static igMetaField *k_objectList;
    static igMetaField *k_stringList;
    void clear();
};
}
}

#endif
