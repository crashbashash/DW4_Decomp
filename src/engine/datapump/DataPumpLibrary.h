#ifndef DW4_DATA_PUMP_LIBRARY_H
#define DW4_DATA_PUMP_LIBRARY_H

#include "dw4/core/__internalObjectList.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igUnsignedIntArrayMetaField.h"
#include "dw4/datapump/igBoolObject.h"
#include "dw4/datapump/igDataPumpInfo.h"
#include "dw4/datapump/igDataPumpManager.h"
#include "dw4/datapump/igFloatObject.h"
#include "dw4/datapump/igIntObject.h"
#include "dw4/datapump/igLongStack.h"
#include "dw4/datapump/igMatrixObjectList.h"
#include "dw4/datapump/igMatrixStack.h"
#include "dw4/datapump/igMersenneTwisterRandomNumber.h"
#include "dw4/datapump/igNonRefCountedMatrixObjectList.h"
#include "dw4/datapump/igNonRefCountedObjectStack.h"
#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/maths/igQuaternionfList.h"
#include "dw4/maths/igVec3fList.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"

#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igObject.h"

#include "dw4/core/igMetaObject.h"
#include "dw4/core/igRegistry.h"
namespace Gap {
void _libIGDataPump_Init();
}
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igNamedObject.h"
extern "C" void igCompressVec3fListRange(igVec3fList *list, unsigned short *quantized, float minimum, float range);

#include <stdio.h>
#include "dw4/datapump/igUtils.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igStringObj.h"
#include "dw4/datapump/igMatrixObject.h"
#include "dw4/datapump/igCompressVec.h"


extern "C" void igCompressVec4fListRange(igQuaternionfList *list, short *quantized, float minimum, float range);

#endif
