#ifndef DW4_DATA_PUMP_LIBRARY_H
#define DW4_DATA_PUMP_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/datapump/igDataPumpInfo.h"
#include "dw4/maths/igVec3f.h"

#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igUnsignedIntArrayMetaField.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igMetaField.h"

#include "dw4/core/igMetaObject.h"
#include "dw4/core/igRegistry.h"
extern "C" void DataPumpLibrary_MarkRegistered(void);
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igObjectList.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igInfo.h"
extern "C" void igCompressVec3fListRange(Gap::Math::igVec3fList *list, unsigned short *quantized, float minimum, float range);

typedef void (*Notify)(int);
#include "dw4/datapump/igDataPumpManager.h"
#include <stdio.h>
#include "dw4/datapump/igRegistryValue.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igStringObj.h"
#include "dw4/datapump/igMatrixObject.h"
#include "dw4/datapump/igCompressVec.h"

/* A new igStringObj, a class core still declares as a flat struct; its conversion gives it _instantiateRef. */
static inline igStringObj *instantiateStringObj() {
    igTypeWrapper<igStringObj> type = igTypeWrapper<igStringObj>();
    return (igStringObj *)igStringObj_Create(0);
}

/* The kit's igMetaObject::isNotOfType. */
static inline bool isNotOfType(igMetaObject *meta, igMetaObject *type) { return !(igMetaObject_IsOfType(meta, type) != 0); }

extern "C" void igCompressVec4fListRange(Gap::Math::igQuaternionfList *list, short *quantized, float minimum, float range);

#endif
