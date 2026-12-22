#ifndef DW4_BASE_LIBRARY_H
#define DW4_BASE_LIBRARY_H

#include "dw4/support/reflected.h"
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
#include "dw4/core/igInfo.h"
#include "dw4/core/igRegistry.h"
#include "dw4/core/igStringMetaField.h"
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
igResult copyField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest);
/* Reads `field` of `object` from the entry `key` of a registry section, by the field's type, and logs the value read
 * through `log`. Returns whether the field was set. */
bool configureField(igRegistry *registry, igInterfaced *log, igStringObj *key, int section, igMetaField *field, igObject *object);
/* Reads every field of `object` that the registry section names. */
bool configureFields(igObject *object, igRegistry *registry, igInterfaced *log, int section);
}
}

extern "C" {
void BaseLibrary_MarkRegistered(void);
}

namespace Gap {
namespace Opt {
bool defaultApplyAnimationDatabase(igAnimationDatabase *animDB, igOptBase *opt);
bool defaultApplySceneInfo(igSceneInfo *sceneInfo, igOptBase *opt);
}
}

#endif
