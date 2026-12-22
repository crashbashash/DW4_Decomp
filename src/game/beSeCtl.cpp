#include "dw4/support/reflected.h"
#include "dw4/core/igTDataList.h"
#include "dw4/scenegraph/igCommonTraversalDispatchView.h"
#include "dw4/game/beResetNode.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beSeCtl.h"
#include "dw4/game/beSeInfo.h"
#include "dw4/game/beSound.h"
#include "dw4/scenegraph/igAttrStackManager.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/attrs/igModelViewMatrixAttr.h"
#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/attrs/igTimeAttr.h"
#include "dw4/scenegraph/igTraversal.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include <string.h>
#include "dw4/support/emptyString.h"

extern "C" int beResetNode_TraverseCallback(void *node, void *traversal);
struct AttrStackOps {
    static inline igAttrStack *stackFor(igAttrStackManager *mgr, int index) {
        return ((igAttrStack **)((igAttrStackList *)mgr->_attrStacks)->_data)[((int *)mgr->_attrStackIndexTable)[index]];
    }
};
extern "C" int beResetNode_Traverse(beResetNode *node, igCommonTraversal *trav);
extern "C" char ACTION_BROADCAST_3[];
extern "C" char MODELCTRL_13[];
extern "C" char SETSOUND[];

int beResetNode_TraverseCallback(void *node, void *traversal) {
    return beResetNode_Traverse((beResetNode *)traversal, (igCommonTraversal *)node);
}

int beResetNode_Traverse(beResetNode *node, igCommonTraversal *trav) {
    float t[3];
    long long time;
    float m[16];
    Gap::Attrs::igModelViewMatrixAttr *matAttr;
    Gap::Attrs::igTimeAttr *timeAttr;
    igAttrStackManager *mgr = (igAttrStackManager *)trav->_attrStack;
    igObjectList *mvStack = (igObjectList *)AttrStackOps::stackFor(mgr, Gap::Attrs::igModelViewMatrixAttr::getClassMeta()->_id);
    igMatrix44f_MakeIdentity(m);
    matAttr = 0;
    if (node->_isResetRotAndScale) {
        igMatrix44f_CopyMatrix(m, trav->_viewMat);
        int lastIdx = mvStack->_count - 1;
        igMatrix44f_GetTranslation((float *)((int *)mvStack->_data)[lastIdx] + 3, t);
        igMatrix44f_SetTranslation(m, t);
        matAttr = ((Gap::Sg::igModelViewMatrixAttrPool *)trav->_matrixPool)->allocate();
        matAttr->setMatrix((const igMatrix44f &)m);
    }
    time = 0;
    timeAttr = 0;
    if (node->_isResetTime) {
        Gap::Sg::igTimeAttrPool *pool = (Gap::Sg::igTimeAttrPool *)trav->_timePool;
        time = ((long long *)((igLongList *)trav->_timeStack)->_data)[0];
        timeAttr = pool->allocate();
        timeAttr->_time = time;
    }
    if (node->_isResetTime)
        ((igCommonTraversalDispatchView *)trav)->pushTime(time);
    if (node->_isResetTime) {
        ((Gap::Sg::igAttrStackManager *)mgr)->fastPushAttr((Gap::Attrs::igAttr *)timeAttr);
    }
    if (node->_isResetRotAndScale) {
        ((Gap::Sg::igAttrStackManager *)mgr)->fastPushAttr((Gap::Attrs::igAttr *)matAttr);
    }
    int r = igTraversal_TraverseChildren((Gap::Sg::igTraversal *)trav, (Gap::Sg::igNode *)node);
    if (node->_isResetRotAndScale) {
        ((Gap::Sg::igAttrStackManager *)mgr)->fastPopAttr((Gap::Attrs::igAttr *)matAttr);
    }
    if (node->_isResetTime) {
        ((Gap::Sg::igAttrStackManager *)mgr)->fastPopAttr((Gap::Attrs::igAttr *)timeAttr);
    }
    if (node->_isResetTime)
        ((igCommonTraversalDispatchView *)trav)->popTime();
    if (r == 2)
        return 2;
    return 0;
}

void beResetNode_RegisterTraversal(void) {
    igMetaObject *meta = (igMetaObject *)Gap::Bec::beResetNode::getClassTypeSafe();
    Gap::Sg::igTraversal::_setFunction(Gap::Sg::igCommonTraversal::_getTraversalFunctions(), meta, (igTraversalFunction *)beResetNode_TraverseCallback);
}

namespace Gap {
namespace Bec {

void beSeCtl::prepare() {
    if (_sndMng == 0) {
        _sndMng = (beSound *)_insight->getManagerByType(Gap::Bec::beSound::getClassMeta());
    }
}

void beSeCtl::onAddRam(beBaseInfoRam *ram)
{
    beMessenger_RegisterReceiver((::beMessenger *)_messenger, (::beBaseInfoRam *)ram, ACTION_BROADCAST_3, 0, -1);
}

igMetaObject *beSeCtl::getInfoMeta()
{
    return beSeInfo::getClassMeta();
}

void beSeCtl::updateRam(beBaseInfoRam *ram)
{
}

int beSeCtl::onMessage(beBaseInfoRam *ramArg, beMessengerWork *workArg) {
    ::beBaseInfoRam *ram = (::beBaseInfoRam *)ramArg;
    ::beMessengerWork *work = (::beMessengerWork *)workArg;
    int modelIndex;
    int modelName;
    ::beSeDataList *actions;
    int j;
    long long delay;
    ::beBaseInfoDataList *models;
    ::beSeInfo *info;
    ::beSeInfoData *model;
    int i;
    int off;
    int actionName;
    int ramNo;
    ::beSeData *action;
    const char *p;

    modelIndex = -1;
    actionName = work->_message;
    modelName = work->_infoName;
    ramNo = work->_ramNo;
    info = (::beSeInfo *)ram->_parentInfo;
    models = (::beBaseInfoDataList *)info->_dataList;
    i = 0;
    if (0 < models->_count) {
        off = 0;
        do {
            model = (::beSeInfoData *)*(int *)((char *)models->_data + off);
            p = (const char *)model->_name;
            if (strcmp(p != 0 ? p : emptyString, (const char *)modelName) == 0) {
                modelIndex = i;
            }
            i += 1;
            off += 4;
        } while (i < models->_count);
    }
    if (modelIndex == -1) {
        return 1;
    }
    model = ((::beSeInfoData **)models->_data)[modelIndex];
    actions = (::beSeDataList *)model->_actionList;
    j = 0;
    if (0 < actions->_count) {
        off = 0;
        do {
            action = *(::beSeData **)((char *)actions->_data + off);
            p = (const char *)action->_name;
            if (strcmp(p != 0 ? p : emptyString, (const char *)actionName) == 0) {
                delay = action->_delay;
                beMessenger_SelectReceivers((::beMessenger *)_messenger, (const char *)MODELCTRL_13, (const char *)modelName, ramNo);
                beMessenger_AppendString((::beMessenger *)_messenger, (const char *)action->_sound);
                beMessenger_AppendFloat((::beMessenger *)_messenger, (float)delay);
                beMessenger_DispatchSelected((::beMessenger *)_messenger, (const char *)SETSOUND);
            }
            j += 1;
            off += 4;
        } while (j < actions->_count);
    }
    return 1;
}
}
}
