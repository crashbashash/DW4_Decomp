#include "dw4/support/reflected.h"
#include "dw4/game/beCri.h"
#include "dw4/game/beSystem.h"
#include "dw4/core/igDataLists.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igObject.h"
#include "dw4/support/emptyString.h"

extern "C" char text_stagis08_igb[];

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
    beCri_ReleasePartitions((::beCri *)_insight->getManagerByType(beCri::getClassMeta()));
}

bool beNDMWAfsSetup::appendInfo(igInfo *info) {
    if (info->isOfType(beNDMWAfsSetupInfo::getClassMeta())) {
        ::beCri *cri = (::beCri *)_insight->getManagerByType(beCri::getClassMeta());
        if (cri == 0) return false;
        _infoList->append(info);
        _insight->schedule(this);
        beNDMWAfsSetupInfo *setup = (beNDMWAfsSetupInfo *)info;
        beNDMWAfsSetupDataList *files = setup->_dataList;
        beCri_SetupPartitions(cri, files->getCount(), (int)setup->_insideFiles.p);
        int i;
        for (i = 0; i < files->getCount(); i++) {
            beNDMWAfsSetupData *data = files->get(i);
            int count = data->_fileCount;
            beCri_LoadPartition(cri, i, data->_name ? (const char *)data->_name : emptyString, count);
        }
        beSystem *system = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
        system->_nextStage = text_stagis08_igb;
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

