#ifndef DW4_ATTRS_LIBRARY_H
#define DW4_ATTRS_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igTDataList.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/attrs/igLightAttr.h"
#include "dw4/attrs/igMipMapAttr.h"
#include <string.h>
#include <stdio.h>
#include "dw4/support/softfloat.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igRegistry.h"
#include "dw4/gfx/igPsx2VisualContext.h"
#include <math.h>
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/maths/igIntersect.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igDataLists.h"
#include "dw4/game/beModelCtrlInfo.h"
#include "dw4/core/StringPool.h"
#include "dw4/gfx/GfxMetaEnums.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igInfo.h"
typedef void (*igMetaObjectCallback)();
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igDoubleMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igObjectRefArrayMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igShortMetaField.h"
#include "dw4/core/igUnsignedCharMetaField.h"
#include "dw4/core/igUnsignedIntMetaField.h"
#include "dw4/core/igUnsignedShortMetaField.h"
#include "dw4/maths/igVec3fList.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/runtime/New.h"

extern "C" void AttrsLibrary_MarkRegistered(void);

extern "C" igMetaObject *igInfo_GetPublishedMetaObject(void);

typedef igSmartPointer<igObject> igObjectPointer;

#include "dw4/gfx/igComponentEditInfo.h"
#include "dw4/gfx/igParticleArray.h"

extern "C" void igVertexArray2_Reset(void);

extern "C" void igVertexArray_SetUsageFlags(Gap::Gfx::igVertexArray *vertexArray, unsigned int flags);

extern "C" void igPointSpriteExt_SetSpriteSize(Gap::Gfx::igPointSpriteExt *ext, float size);

extern "C" int igVisualContext_GetScissorType(igVisualContext *self);
class Destination : public igObject { public: };

struct Attr { char p[12]; Destination *f12; };

extern "C" void igPointSpriteExt_SetSpriteSizeSpace(Gap::Gfx::igPointSpriteExt *ext, IG_GFX_SPRITE_SIZE_SPACE space);

#include "dw4/datapump/igMatrixObject.h"

extern "C" int igNamedObject_GetMeta(void);
extern "C" igMetaObject *igVec3fList_GetMeta(void);
extern "C" int igVec3fList_GetElementSize(void);
extern "C" void igVec3fList_TrimCapacity(Gap::Math::igVec3fList *list);

extern "C" igSmartPointer<igObject> *igSmartPointer_igVertexArray2_Destruct(igSmartPointer<igObject> *self, short deleteFlag);

#endif
