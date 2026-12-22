#include "dw4/insight/igInsightCore.h"
#include "dw4/scenegraph/igActorInfo.h"
#include "dw4/viewer/igActorManager.h"

namespace Gap {
namespace Viewer {

/* The far end of the depth range for skeletons: the nearest fifth of the whole, so that they stand in front of the models. */
#define SKELETON_FAR_DEPTH 0.2f

/* Nothing in the game draws through the two viewports, whose size stays 0. */
void igActorManager::begin() {
    _vsim = (igViewerSceneInfoManager *)_insight->getManagerByType(igViewerSceneInfoManager::getClassMeta());
    _viewport->setRegion(0, 0, 0, 0, 0.0f, 1.0f);
    _skelViewport->setRegion(0, 0, 0, 0, 0.0f, SKELETON_FAR_DEPTH);
}

void igActorManager::end() {
}

void igActorManager::registerToInsight() {
    _insight->schedule(this);
}

void igActorManager::unRegisterFromInsight() {
    _insight->unschedule(this);
}

void igActorManager::removeAllInfos() {
    _actors->removeAll();
}

bool igActorManager::appendInfo(igInfo *info) {
    if (info->isOfType(igActorInfo::getClassTypeSafe())) {
        igActorInfo *actorInfo = (igActorInfo *)info;
        for (int i = 0; i < actorInfo->getActorList()->getCount(); i++) {
            addUniqueActor(actorInfo->getActorList()->get(i));
        }
        return true;
    }
    return false;
}

void igActorManager::addUniqueActor(igActor *actor) {
    if (_actors->find(actor, 0) < 0) {
        _actors->append(actor);
    }
}

void igActorManager::update() {
}
}
}
