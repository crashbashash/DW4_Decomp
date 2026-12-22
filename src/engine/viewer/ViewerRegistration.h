#ifndef DW4_VIEWER_REGISTRATION_H
#define DW4_VIEWER_REGISTRATION_H

#include "dw4/core/__internalObjectList.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igStructMetaField.h"
#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/maths/igVec2fMetaField.h"
#include "dw4/maths/igVec3fMetaField.h"
#include "dw4/viewer/igActorManager.h"
#include "dw4/viewer/igCameraMode.h"
#include "dw4/viewer/igFlyMode.h"
#include "dw4/viewer/igLogoRenderer.h"
#include "dw4/viewer/igPickMode.h"
#include "dw4/viewer/igRotateMode.h"
#include "dw4/viewer/igViewerAction.h"
#include "dw4/viewer/igViewerDataPumpManager.h"
#include "dw4/viewer/igViewerLoadingFileMessage.h"
#include "dw4/core/igSmartPointer.h"


#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/gui/igBitmapFont.h"
#include "dw4/core/igStringObj.h"

#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igArkCore.h"
#include "dw4/support/gap_classes.h"
namespace Gap {
void _libIGViewer_Init();
}
#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/attrs/igLightAttr.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/scenegraph/igIntersectTraversal.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/viewer/ViewerInlineCopies.h"

#endif
