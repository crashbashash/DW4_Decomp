#ifndef DW4_WINDOW_INPUT_LIBRARY_H
#define DW4_WINDOW_INPUT_LIBRARY_H

#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatArrayMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igUnsignedCharArrayMetaField.h"
#include "dw4/core/igUnsignedShortMetaField.h"
#include "dw4/gfx/igVisualContextTypes.h"
#include "dw4/windowinput/igDefaultInterfaceManager.h"
#include "dw4/windowinput/igPsx2Controller.h"
#include "dw4/windowinput/igPsx2ControllerManager.h"
#include "dw4/windowinput/igPsx2Window.h"
#include "dw4/support/version.h"
#include "dw4/core/igSmartPointer.h"

#include "dw4/core/igMetaObject.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/support/gap_classes.h"
extern "C" bool g_WindowInputLibrary_registered;
namespace Gap {
void _libIGDisplay_Init();
}
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igArkCore.h"
#include "dw4/sony/libpad.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemory.h"
struct PadActAlign {
    unsigned char data[6];
};
#include "dw4/core/igResult.h"
#include <string.h>
#include "dw4/core/igStringObj.h"
#include "dw4/core/igRegistry.h"
#include <stdio.h>
#include "dw4/support/softfloat.h"
#include "dw4/sony/libmtap.h"
#include "dw4/core/igPsx2File.h"
#if VERSION == VERSION_JPN
#include "dw4/sony/libkernl.h"
#include "dw4/sony/sif.h"
#endif

#endif
