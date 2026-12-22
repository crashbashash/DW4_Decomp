#ifndef DW4_WINDOW_INPUT_LIBRARY_H
#define DW4_WINDOW_INPUT_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"

#include "dw4/core/igMetaObject.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatArrayMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igUnsignedCharArrayMetaField.h"
#include "dw4/core/igUnsignedShortMetaField.h"
#include "dw4/gfx/igVisualContext.h"
#include "dw4/core/igMemoryPoolType.h"
extern "C" unsigned char g_WindowInputLibrary_registered;
extern "C" void WindowInputLibrary_MarkRegistered(void);
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igObjectList.h"
extern "C" igMetaObject *igNonRefCountedObjectStack_GetPublishedMetaObject(void);
extern "C" igMetaObject *igNonRefCountedObjectStack_GetMeta(void);
#include "dw4/sony/libpad.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemory.h"
struct PadActAlign {
    unsigned char data[6];
};
#include "dw4/core/igResult.h"
#include "dw4/core/igMemoryPoolView.h"
#include <string.h>
#include "dw4/core/igStringObj.h"
#include "dw4/core/igRegistry.h"
#include <stdio.h>
#include "dw4/support/softfloat.h"
#include "dw4/sony/libmtap.h"
#include "dw4/core/igPsx2File.h"
extern "C" void igNonRefCountedObjectStack_TrimCapacity(igDataList *list);

#endif
