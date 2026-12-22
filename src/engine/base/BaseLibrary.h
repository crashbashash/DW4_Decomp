#ifndef DW4_BASE_LIBRARY_H
#define DW4_BASE_LIBRARY_H

#include "dw4/base/igItemBase.h"
#include "dw4/base/igItemDataBaseField.h"
#include "dw4/base/igItemInterface.h"
#include "dw4/base/igIterateDerived.h"
#include "dw4/base/igIterateField.h"
#include "dw4/base/igIterateGraph.h"
#include "dw4/base/igListenerInterface.h"
#include "dw4/base/igLockBase.h"
#include "dw4/base/igLockInterface.h"
#include "dw4/base/igLogInterface.h"
#include "dw4/base/igMessageInterface.h"
#include "dw4/base/igOptBase.h"
#include "dw4/base/igOptInterface.h"
#include "dw4/core/__internalObjectList.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igUnsignedCharMetaField.h"
#include "dw4/core/igUnsignedIntMetaField.h"
#include "dw4/scenegraph/igActor.h"
#include "dw4/scenegraph/igSceneInfo.h"
#include "dw4/scenegraph/igSegment.h"
#include "dw4/support/unregisteredClasses.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/support/typecast.h"
#include "dw4/core/igTDataList.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igRegistry.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igCharMetaField.h"
#include "dw4/core/igDoubleMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igShortMetaField.h"
#include "dw4/core/igUnsignedLongMetaField.h"
#include "dw4/core/igUnsignedShortMetaField.h"
#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/maths/igVec2fMetaField.h"
#include "dw4/maths/igVec3fMetaField.h"
#include "dw4/maths/igVec4fMetaField.h"
#include "dw4/maths/igVec4ucMetaField.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igMatrix44d.h"
#include "dw4/maths/igVec2d.h"
#include "dw4/maths/igVec2f.h"
#include "dw4/maths/igVec3d.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec3uc.h"
#include "dw4/maths/igVec4uc.h"
#include "dw4/maths/unregisteredMetaFields.h"
#include "dw4/support/ClassRegistration.h"
#include <stdio.h>
#include "dw4/support/emptyString.h"
#include "dw4/core/igStringRef.h"


namespace Gap {
namespace Opt {
igResult copyField(igMetaField *sourceField, igObject *source, igMetaField *destField, igObject *dest);
/* Reads `field` of `object` from the entry `key` of a registry section, by the field's type, and logs the value read
 * through `log`. Returns whether the field was set. */
bool configureField(igRegistry *registry, igInterfaced *log, igStringObj *key, int section, igMetaField *field, igObject *object);
/* Reads every field of `object` that the registry section names. */
bool configureFields(igObject *object, igRegistry *registry, igInterfaced *log, int section);
}
}

namespace Gap {
void _libIGOpt_Init();
}

namespace Gap {
namespace Opt {
bool defaultApplyAnimationDatabase(igAnimationDatabase *animDB, igOptBase *opt);
bool defaultApplySceneInfo(igSceneInfo *sceneInfo, igOptBase *opt);
}
}

#endif
