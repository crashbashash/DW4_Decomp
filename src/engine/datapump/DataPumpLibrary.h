#ifndef DW4_DATA_PUMP_LIBRARY_H
#define DW4_DATA_PUMP_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"

#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igObject.h"

#include "dw4/core/igMetaObject.h"
#include "dw4/core/igRegistry.h"
extern "C" void DataPumpLibrary_MarkRegistered(void);
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igInfo.h"
extern "C" void igCompressVec3fListRange(igVec3fList *list, unsigned short *quantized, float minimum, float range);

typedef void (*Notify)(int);
#include <stdio.h>
#include "dw4/datapump/igUtils.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igStringObj.h"
#include "dw4/datapump/igMatrixObject.h"
#include "dw4/datapump/igCompressVec.h"

/* The kit's igMetaObject::isNotOfType. */
static inline bool isNotOfType(igMetaObject *meta, igMetaObject *type) { return !(meta->isOfType(type) != 0); }

extern "C" void igCompressVec4fListRange(igQuaternionfList *list, short *quantized, float minimum, float range);

#endif
