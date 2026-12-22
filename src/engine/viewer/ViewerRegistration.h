#ifndef DW4_VIEWER_REGISTRATION_H
#define DW4_VIEWER_REGISTRATION_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"


#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igStructMetaField.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/gui/igBitmapFont.h"
#include "dw4/core/igPointerList.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/core/igStringObj.h"

#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igMemoryPoolType.h"
typedef struct ObjectRefTarget { int word0; int references; } ObjectRefTarget;
typedef struct ObjectRefWord { ObjectRefTarget *value; } ObjectRefWord;
extern "C" void ViewerLibrary_MarkRegistered(void);
#include "dw4/insight/igInfoManager.h"
extern "C" void** igFont_igSmartPointer_igAttrList_Destruct(void**, int);
#include "dw4/core/StringPool.h"
extern "C" igSmartPointer<igObject> *igSmartPointer_igAlphaStateAttr_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igNamedObject.h"
extern "C" ObjectRefWord* igSmartPointer_igIntersectTraversal_Destruct(ObjectRefWord*, int);
#include "dw4/attrs/igLightAttr.h"
#include "dw4/gfx/GfxMetaEnums.h"
#include "dw4/scenegraph/igIntersectTraversal.h"
#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/viewer/ViewerInlineCopies.h"

#endif
