#ifndef DW4_COLLISION_LIBRARY_H
#define DW4_COLLISION_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/support/ClassRegistration.h"

#include "dw4/core/igMetaObject.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igMemoryPoolType.h"
extern "C" unsigned char g_CollisionLibrary_registered;
extern "C" void CollisionLibrary_MarkRegistered(void);
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igIGBFile.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igInfo.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObjectList.h"
#include "dw4/scenegraph/igGroup.h"
#include "dw4/scenegraph/igTransform.h"
#include "dw4/attrs/igGeometryAttr.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igNode.h"
#include "dw4/core/igDataLists.h"
#include "dw4/support/list-services.h"

#endif
