#ifndef DW4_BEC_LIBRARY_H
#define DW4_BEC_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igObject.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/game/be.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/beDemoManager.h"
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
#include "dw4/core/igTDataList.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/support/emptyString.h"
#include "dw4/maths/igVec3fList.h"

namespace Gap {
void _libBec_Init();
}
/* Deleting destructor; the deletion flag is a signed short. */
struct R { int vt; unsigned int rc; };
/* The insight object's clock (+80, 64 bits). */
struct Insight {
    static long long Get(igInsightCore *i) { return i->_worldTime; }
};
// clang-format off

#endif
