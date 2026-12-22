#ifndef DW4_SCENE_SEARCH_LIBRARY_H
#define DW4_SCENE_SEARCH_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMetaObject.h"

typedef void (*igMetaObjectCallback)();
typedef igMetaField *(*FieldFactory)(struct igMemoryPoolView *pool);

extern "C" void SceneSearchLibrary_MarkRegistered(void);

#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igStringMetaField.h"
/* The metaenum of igSearchSceneGraph's _nextOfTypeCode, created on first use. */
extern "C" int igSearchSceneGraph_GetApplicationFindTypeMetaEnum(void);

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igMetaField.h"

#include "dw4/scenegraph/igActor.h"
#include "dw4/base/igIterateGraph.h"


#endif
