#ifndef DW4_CORE_LIBRARY_H
#define DW4_CORE_LIBRARY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTDataList.h"
#include "dw4/core/igMemoryPoolList.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igEventData.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igSystemMemory.h"
#include "dw4/core/igRegistry.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igOutput.h"
#include "dw4/core/igPsx2File.h"
#include "dw4/core/igTimer.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igPsx2MediaFile.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igInfo.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igobject_release.h"
#include "dw4/core/igDriverDatabase.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/support/emptyString.h"
#include "dw4/core/igSemaphore.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
void _libIGCore_Init();
}

extern "C" void igObject_FreeStorage(const igObject *object, void *storage);
extern "C" char *igMetaEnum_GetNamesByMask(char *buffer, int size, int mask, igMetaEnum *metaEnum);
extern "C" char *igMetaEnum_GetValueName(char *buffer, int size, int value, igMetaEnum *metaEnum);

/* An object record in an .igb object section: its meta-object index and byte size, then (old format)
 * the count of persistent fields written. */
struct FieldRecordHead { int kind; int size; int fieldCount; };

#endif
