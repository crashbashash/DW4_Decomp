#ifndef DW4_COLLISION_LIBRARY_H
#define DW4_COLLISION_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/support/ClassRegistration.h"

#include "dw4/core/igMetaObject.h"
class igMemoryPoolView;
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igStringMetaField.h"
extern "C" unsigned char g_CollisionLibrary_registered;
extern "C" void CollisionLibrary_MarkRegistered(void);
extern "C" igMetaObject *g_igCreateCollisionDatabase_metaObject;
extern "C" igMetaObject *igCreateCollisionDatabase_GetMetaObject(void);
struct W { int *vt; int f[19]; };
#include "dw4/core/igObject.h"
extern "C" int g_igCreateCollisionDatabase_vtable[4];
#include "dw4/core/igObjectSystem.h"
#include "dw4/base/igOptBase.h"
#include "dw4/core/igIGBFile.h"
#include "dw4/core/igDirectory.h"
extern "C" int igCreateCollisionDatabase_GetVTable(void);
struct S_temp_a0 { char pad4[4]; int f4; };
struct O { S_temp_a0 *m; };
extern "C" O *igSmartPointer_igCollisionGrid_Destruct(O *arg0, short arg1);
extern "C" void igCreateCollisionDatabase_EnsureRegistered(void);
extern "C" CallbackArray *igCreateCollisionDatabase_Register(void);
extern "C" void igCreateCollisionDatabase_GetMetaObjectFunction(void);
extern "C" void igCreateCollisionDatabase_InitFields(void);
#include "dw4/core/StringPool.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igInfo.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObjectList.h"
#include "dw4/scenegraph/igGroup.h"
#include "dw4/scenegraph/igTransform.h"
/* A new sphere bounding the vertices of `geometry` (Ritter's method). */
#include "dw4/attrs/igGeometryAttr.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igNode.h"
#include "dw4/core/igDataLists.h"
#include "dw4/support/list-services.h"
extern "C" int Gap__igCreateCollisionDatabase__vfunc_31(void);
extern "C" int Gap__igCreateCollisionDatabase__vfunc_33(void);
extern "C" igMetaObject *igCreateCollisionDatabase_GetMeta(void);

#endif
