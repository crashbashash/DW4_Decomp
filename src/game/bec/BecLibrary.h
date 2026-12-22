#ifndef DW4_BEC_LIBRARY_H
#define DW4_BEC_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igObject.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/game/be.h"
#include "dw4/game/beAction2.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/beDataBase.h"
#include "dw4/game/beDemoManager.h"
#include "dw4/game/beFont.h"
#include "dw4/game/beGenerater.h"
#include "dw4/game/beHitLandDelivInfo.h"
#include "dw4/game/beLayerCtl.h"
#include "dw4/game/beLightCtrl.h"
#include "dw4/game/beMatCtrl.h"
#include "dw4/game/beMeterCtrl.h"
#include "dw4/game/beMovie.h"
#include "dw4/game/beNumberCtrl.h"
#include "dw4/game/beParticleCtrl2.h"
#include "dw4/game/bePoint01.h"
#include "dw4/game/beSaveUtil.h"
#include "dw4/game/beSelectCtrl.h"
#include "dw4/game/beSound.h"
#include "dw4/game/beStaticInfoCtl.h"
#include "dw4/game/beSwitchCtrl.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/gui/igBitmapFont.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igInfo.h"
#include "dw4/insight/igInfoManager.h"

#include "dw4/scenegraph/igIntersectTraversal.h"
#include "dw4/lua/igLuaGlue.h"
#include "dw4/game/igModelViewMatrixBoneSelectList.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igArkCore.h"
#include "dw4/gfx/igParticleArray.h"
#include "dw4/core/igStringObj.h"
#include "dw4/gfx/igVertexArray.h"
#include <string.h>
static inline int isValid(igMetaObject *m) { return (m->_validity & 4) != 0; }
#define BEDATABASE_NO_INDEX (-1)
#include "dw4/core/igTDataList.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/support/emptyString.h"
#include "dw4/maths/igVec3fList.h"
#include "dw4/core/igCharList.h"
#include "dw4/core/igShortList.h"

extern "C" void BecLibrary_MarkRegistered(void);
/* Deleting destructor; the deletion flag is a signed short. */
struct R { int vt; unsigned int rc; };
/* The insight object's clock (+80, 64 bits). */
struct Insight {
    static long long Get(igInsightCore *i) { return i->_worldTime; }
};
/* Structural ABI view of the static-init callback list the registrars return; never defined here. */
struct StaticInitCallbacks;
// clang-format off

#endif
