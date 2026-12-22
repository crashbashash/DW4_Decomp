#ifndef DW4_COLLISION_LIBRARY_H
#define DW4_COLLISION_LIBRARY_H

#include "dw4/attrs/igGeometryAttr.h"
#include "dw4/base/igIterateGraph.h"
#include "dw4/collision/igBoundingSphereMaker.h"
#include "dw4/collision/igCollisionGridHelper.h"
#include "dw4/collision/igCollisionInfo.h"
#include "dw4/collision/igCreateCollisionDatabase.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIGBFile.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/maths/igVec3fMetaField.h"
#include "dw4/scenegraph/igGeometry.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/support/ClassRegistration.h"

#include "dw4/core/igMetaObject.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/support/gap_classes.h"
extern "C" bool g_CollisionLibrary_registered;
namespace Gap {
void _libIGCollision_Init();
}
#include "dw4/core/igObject.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/core/igDataLists.h"

#endif
