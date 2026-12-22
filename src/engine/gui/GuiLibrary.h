#ifndef DW4_GUI_LIBRARY_H
#define DW4_GUI_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTDataList.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/gui/igBitmapFont.h"
#include "dw4/gui/igBoxComponent.h"
#include "dw4/scenegraph/igHit.h"

#include "dw4/support/ClassRegistration.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igStringMetaField.h"

#include "dw4/core/igMetaObject.h"
#include "dw4/core/igDataLists.h"
extern "C" bool g_GuiLibrary_registered;
extern "C" void GuiLibrary_MarkRegistered(void);
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igArkCore.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igMemory.h"
extern "C" igMousePosObserver *g_activeMousePosObserver;
#include "dw4/scenegraph/igIntersectTraversal.h"
#include "dw4/scenegraph/igCommonTraversal.h"

#endif
