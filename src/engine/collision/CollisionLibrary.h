#ifndef DW4_COLLISION_LIBRARY_H
#define DW4_COLLISION_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/support/ClassRegistration.h"

#include "dw4/core/igMetaObject.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/support/gap_classes.h"
extern "C" bool g_CollisionLibrary_registered;
extern "C" void CollisionLibrary_MarkRegistered(void);
#include "dw4/core/igObject.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igInfo.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/core/igDataLists.h"

#endif
