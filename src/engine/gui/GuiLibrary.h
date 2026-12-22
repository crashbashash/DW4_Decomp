#ifndef DW4_GUI_LIBRARY_H
#define DW4_GUI_LIBRARY_H

#include "dw4/attrs/igBlendStateAttr.h"
#include "dw4/attrs/igTextureStateAttr.h"
#include "dw4/core/__internalObjectList.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igUnsignedIntMetaField.h"
#include "dw4/core/igUnsignedShortMetaField.h"
#include "dw4/gui/igActiveComponentsObserver.h"
#include "dw4/gui/igCharMetricsMetaField.h"
#include "dw4/gui/igClearRenderer.h"
#include "dw4/gui/igDefaultAspect.h"
#include "dw4/gui/igEventDispatcher.h"
#include "dw4/gui/igFieldSynchronizer.h"
#include "dw4/gui/igGuiComponentList.h"
#include "dw4/gui/igGuiSystem.h"
#include "dw4/gui/igHotKeyEventReceiver.h"
#include "dw4/gui/igMousePosObserver.h"
#include "dw4/gui/igNotifyEvent.h"
#include "dw4/gui/igOnOffColorChanger.h"
#include "dw4/gui/igRadioGroup.h"
#include "dw4/gui/igRendererOrderedList.h"
#include "dw4/gui/igTextElement.h"
#include "dw4/gui/igWindowSizeObserver.h"
#include "dw4/maths/igAABox.h"
#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/maths/igVec2fMetaField.h"
#include "dw4/maths/igVec3fMetaField.h"
#include "dw4/maths/igVec4fArrayMetaField.h"
#include "dw4/support/version.h"
#if VERSION == VERSION_JPN
#include "dw4/windowinput/igPsx2Keyboard.h"
#include "dw4/windowinput/igPsx2Mouse.h"
#endif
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
namespace Gap {
void _libIGGui_Init();
}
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
