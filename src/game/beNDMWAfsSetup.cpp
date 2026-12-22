#include "dw4/game/beCri.h"
#include "dw4/game/beSystem.h"
#include "dw4/game/ndmw/beNDMWAfsSetup.h"
#include "dw4/game/ndmw/beNDMWAfsSetupInfo.h"
#include "dw4/game/ndmw/beNDMWAfsStageLoad.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igObject.h"
#include "dw4/support/emptyString.h"

namespace Gap {
namespace Bec {

void beNDMWAfsSetup::registerToInsight()
{
}

void beNDMWAfsSetup::unRegisterFromInsight()
{
}

void beNDMWAfsSetup::begin()
{
}

/* Releases the beCri component's partitions. */
void beNDMWAfsSetup::end() {
    ((beCri *)_insight->getManagerByType(beCri::getClassMeta()))->releasePartitions();
}

bool beNDMWAfsSetup::appendInfo(igInfo *info) {
    if (info->isOfType(beNDMWAfsSetupInfo::getClassMeta())) {
        beCri *cri = (beCri *)_insight->getManagerByType(beCri::getClassMeta());
        if (cri == 0) return false;
        _infoList->append(info);
        _insight->schedule(this);
        beNDMWAfsSetupInfo *setup = (beNDMWAfsSetupInfo *)info;
        beNDMWAfsSetupDataList *files = setup->_dataList;
        cri->setupPartitions(files->getCount(), setup->_insideFiles);
        int i;
        for (i = 0; i < files->getCount(); i++) {
            beNDMWAfsSetupData *data = files->get(i);
            int count = data->_fileCount;
            cri->loadPartition(i, data->_name ? (const char *)data->_name : emptyString, count);
        }
        beSystem *system = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
        system->_nextStage = "stagis08.igb";
        system->_isStageLoop = 0;
        return true;
    }
    return false;
}

void beNDMWAfsSetup::removeAllInfos() {
    _infoList->removeAll();
    _infoList->setCapacity(0);
    _insight->unschedule(this);
}

void beNDMWAfsSetup::update()
{
}

void beNDMWAfsStageLoad::doIt()
{
}
}
}

