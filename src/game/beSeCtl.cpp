#include "dw4/game/beMessenger.h"
#include "dw4/game/beResetNode.h"
#include "dw4/game/beSeCtl.h"
#include "dw4/game/beSeInfo.h"
#include "dw4/game/beSeInfoData.h"
#include "dw4/game/beSound.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igTDataList.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/scenegraph/igTraversal.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include <string.h>
#include "dw4/support/emptyString.h"
#include "dw4/game/receivers.h"

namespace Gap {
namespace Bec {

Gap::Sg::IG_TRAVERSAL_RETURN beResetNode::traversalFunction(igTraversal *traversal, igObject *node)
{
    return ((beResetNode *)node)->traverse((igCommonTraversal *)traversal);
}

/* Gives the children a matrix with the node's place but the view's rotation and scale, and the traversal's first
 * time, as the node's two flags ask. */
Gap::Sg::IG_TRAVERSAL_RETURN beResetNode::traverse(igCommonTraversal *traversal)
{
    igAttrStackManager *manager = traversal->_attrStack;
    igAttrStack *stack = manager->getStack(igModelViewMatrixAttr::getClassMeta());
    igMatrix44f matrix;
    igModelViewMatrixAttr *matrixAttr = 0;
    if (_isResetRotAndScale) {
        igVec3f translation;
        matrix = traversal->_viewMat;
        ((igModelViewMatrixAttr *)stack->getTop())->_m.getTranslation(translation);
        matrix.setTranslation(translation);
        matrixAttr = traversal->_matrixPool->allocate();
        matrixAttr->setMatrix(matrix);
    }
    long long time = 0;
    igTimeAttr *timeAttr = 0;
    if (_isResetTime) {
        igTimeAttrPool *pool = traversal->_timePool;
        time = traversal->_timeStack->get(0);
        timeAttr = pool->allocate();
        timeAttr->set(time);
    }
    if (_isResetTime) {
        traversal->pushTime(time);
    }
    if (_isResetTime) {
        manager->fastPushAttr(timeAttr);
    }
    if (_isResetRotAndScale) {
        manager->fastPushAttr(matrixAttr);
    }
    const Gap::Sg::IG_TRAVERSAL_RETURN result = Gap::Sg::igTraverseGroup(traversal, this);
    if (_isResetRotAndScale) {
        manager->fastPopAttr(matrixAttr);
    }
    if (_isResetTime) {
        manager->fastPopAttr(timeAttr);
    }
    if (_isResetTime) {
        traversal->popTime();
    }
    if (result == Gap::Sg::IG_TRAVERSAL_STOP) {
        return Gap::Sg::IG_TRAVERSAL_STOP;
    }
    return Gap::Sg::IG_TRAVERSAL_CONTINUE;
}

void beResetNode::userRegister()
{
    igMetaObject *meta = getClassTypeSafe();
    igTraversal::_setFunction(igCommonTraversal::_getTraversalFunctions(), meta, traversalFunction);
}

void beSeCtl::prepare() {
    if (_sndMng == 0) {
        _sndMng = (beSound *)_insight->getManagerByType(beSound::getClassMeta());
    }
}

void beSeCtl::onAddRam(beBaseInfoRam *ram)
{
    _messenger->registerReceiver(ram, "ACTION_BROADCAST", 0, ANY_RAM);
}

igMetaObject *beSeCtl::getInfoMeta()
{
    return beSeInfo::getClassMeta();
}

void beSeCtl::updateRam(beBaseInfoRam *ram)
{
}

bool beSeCtl::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    int modelIndex = -1;
    const char *actionName = work->_message;
    const char *modelName = work->_infoName;
    int ramNo = work->_ramNo;
    beBaseInfoDataList *models = ram->_parentInfo->_dataList;
    for (int i = 0; i < models->getCount(); i++) {
        if (strcmp(models->get(i)->getName(), modelName) == 0) {
            modelIndex = i;
        }
    }
    if (modelIndex == -1) {
        return 1;
    }
    beSeDataList *actions = ((beSeInfoData *)models->get(modelIndex))->_actionList;
    for (int j = 0; j < actions->getCount(); j++) {
        beSeData *action = actions->get(j);
        if (strcmp(action->getName(), actionName) == 0) {
            long long delay = action->_delay;
            _messenger->selectReceivers("MODELCTRL", modelName, ramNo);
            _messenger->appendString(action->_sound);
            _messenger->appendFloat((float)delay);
            _messenger->dispatchSelected("SETSOUND");
        }
    }
    return 1;
}
}
}
