#ifndef DW4_WINDOW_INPUT_LIBRARY_H
#define DW4_WINDOW_INPUT_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"

#include "dw4/core/igMetaObject.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/support/gap_classes.h"
extern "C" bool g_WindowInputLibrary_registered;
extern "C" void WindowInputLibrary_MarkRegistered(void);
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

#endif
