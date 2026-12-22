#ifndef DW4_INSIGHT_LIBRARY_H
#define DW4_INSIGHT_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/insight/igCommandLine.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/insight/igInfoManager.h"

class igMemoryPoolView;
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igStructMetaField.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igInfoList.h"
#include "dw4/core/igTimer.h"
#include "dw4/core/igReport.h"
#include "dw4/core/igPluginHelper.h"
#include "dw4/gfx/igVisualContext.h"
extern "C" void InsightLibrary_MarkRegistered(void);
#include "dw4/gui/igRenderer.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObjectList.h"
extern "C" igMetaObject *igInfoManager_GetPublishedMetaObject(void);
#include "dw4/core/igDependencyOrderedList.h"
#include "dw4/support/list-services.h"
#include "dw4/core/igStringRef.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "dw4/support/softfloat.h"
#include "dw4/datapump/igRegistryValue.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igFolder.h"
#include "dw4/core/igStringObj.h"
#include "dw4/viewer/ViewerSetup.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igRegistry.h"
#include "dw4/attrs/igAttrPool.h"

#endif
