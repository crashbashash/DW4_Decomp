#include "dw4/support/reflected.h"
#include "dw4/game/beBaseInfoManager.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beSystem.h"
#include "dw4/core/igDataLists.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igObject.h"

extern "C" igMetaObject *beBaseInfoManager_GetMeta(void);

namespace Gap {
namespace Bec {

void beBaseInfoManager::registerToInsight()
{
}

void beBaseInfoManager::unRegisterFromInsight()
{
}

void beBaseInfoManager::begin() {
    prepare();
    _system = (beSystem *)_insight->getManagerByType(g_beSystem_metaObject);
    _messenger = (beMessenger *)_insight->getManagerByType(g_beMessenger_metaObject);
}

void beBaseInfoManager::end()
{
}

bool beBaseInfoManager::appendInfo(igInfo *info) {
    beBaseInfo *added = (beBaseInfo *)info;
    if (getInfoMeta() == added->getMeta()) {
        _infoList->append(added);
        onAddInfo(added);
        int count = added->_ramList->getCount();
        for (int i = 0; i < count; i++) {
            beBaseInfoRam *ram = added->_ramList->get(i);
            ram->_st0 = 0;
            ram->_st3 = 0;
            ram->_st2 = 0;
            ram->_st1 = 0;
            ram->_parentManager = this;
            ram->_parentInfo = added;
            ram->_ramNo = i;
            onAddRam(ram);
        }
        _insight->schedule(this);
        _isUpdateRun = 1;
        return 1;
    }
    return 0;
}

void beBaseInfoManager::onAddRam(beBaseInfoRam *ram)
{
}

void beBaseInfoManager::removeAllInfos() {
    prepare();
    int infoCount = _infoList->getCount();
    for (int infoIndex = 0; infoIndex < infoCount; infoIndex++) {
        beBaseInfoRamList *rams = _infoList->get(infoIndex)->_ramList;
        int ramCount = rams->getCount();
        for (int ramIndex = 0; ramIndex < ramCount; ramIndex++) {
            beBaseInfoRam *ram = rams->get(ramIndex);
            ram->_parentManager = 0;
            ram->_parentInfo = 0;
        }
    }
    _infoList->removeAll();
    _infoList->setCapacity(0);
    _insight->unschedule(this);
    _isUpdateRun = 0;
}

void beBaseInfoManager::update() {
    if (beSystem_IsRunning(_system) && _isUpdateRun != 0 && _system->_isFrameSkip == 0) {
        int infoCount = _infoList->getCount();
        for (int infoIndex = 0; infoIndex < infoCount; infoIndex++) {
            beBaseInfoRamList *rams = _infoList->get(infoIndex)->_ramList;
            int ramCount = rams->getCount();
            for (int ramIndex = 0; ramIndex < ramCount; ramIndex++) {
                updateRam(rams->get(ramIndex));
            }
        }
    }
}
}
}

igMetaObject *beBaseInfoManager_GetMeta(void)
{
    return Gap::Bec::beBaseInfoManager::getClassMeta();
}

