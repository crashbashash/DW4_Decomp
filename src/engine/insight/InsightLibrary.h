#ifndef DW4_INSIGHT_LIBRARY_H
#define DW4_INSIGHT_LIBRARY_H

/* The lists first, in this order: the compiler writes the functions of their base class template in the reverse of the order
 * in which it reads the lists, and this is the one the kit's headers give when its classes are read backwards through the
 * alphabet. */
#include "dw4/insight/igMessageReceiverList.h"
#include "dw4/insight/igInfoManagerList.h"
#include "dw4/insight/igMessageFilterList.h"
#include "dw4/insight/igInsightPluginList.h"

#include "dw4/attrs/igAttrPool.h"
#include "dw4/core/igFolder.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igPluginHelper.h"
#include "dw4/core/igStructMetaField.h"
#include "dw4/insight/igFilterMessageDispatcher.h"
#include "dw4/insight/igFlushRenderer.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/insight/igMessageDefaultReceiver.h"
#include "dw4/insight/igSerialScheduler.h"
#include "dw4/insight/igViewportResizedMessage.h"
#include "dw4/maths/igVec2fMetaField.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/insight/igCommandLine.h"
#include "dw4/insight/igInfoManager.h"

#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igTimer.h"
#include "dw4/core/igOutput.h"
namespace Gap {
void _libIGInsight_Init();
}
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igStringRef.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "dw4/datapump/igUtils.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igRegistry.h"

#endif
