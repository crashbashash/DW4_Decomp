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
#include "dw4/attrs/igAttr.h"
#include "dw4/attrs/igAttrApply.h"
#include <math.h>
#include "dw4/core/igArkCore.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/maths/igIntersect.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/gfx/GfxMetaEnums.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igInfo.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/maths/igVec3fList.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/runtime/New.h"

extern "C" void AttrsLibrary_MarkRegistered(void);


typedef igSmartPointer<igObject> igObjectPointer;

#include "dw4/gfx/igComponentEditInfo.h"
#include "dw4/gfx/igParticleArray.h"




class Destination : public igObject { public: };

struct Attr { char p[12]; Destination *f12; };


#include "dw4/datapump/igMatrixObject.h"



#endif
