#include "dw4/game/beLua.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/beTimer.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igObject.h"
#include "dw4/game/gameLimits.h"
#include <string.h>

namespace Gap {
namespace Bec {

void beTimer::registerToInsight()
{
}

void beTimer::unRegisterFromInsight()
{
}

void beTimer::begin() {
    _system = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
    _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
    _luaManager = (beLua *)_insight->getManagerByType(beLua::getClassMeta());
}

void beTimer::end()
{
}

bool beTimer::appendInfo(igInfo *info) {
    return 0;
}

void beTimer::removeAllInfos() {
    _dataList->removeAll();
}

bool beTimer::hasPadInput() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        bePadData *pad = _padManager->getPadForPlayer(i);
        bool idle = !pad->_lStk;
        if (!idle) return 1;
        if (pad->_button != 0) return 1;
    }
    return 0;
}

void beTimer::update() {
    if (_dataList->getCount() != 0) {
        long long old = _oldWorldTime;
        long long now = _insight->_worldTime;
        long long elapsed = now - old;
        _oldWorldTime = now;
        if (_system->isRunning() != 0) {
            int count = _dataList->getCount();
            for (int i = 0; i < count; i++) {
                beTimerData *timer = _dataList->get(i);
                if (timer->_resetCondition != 0) {
                    bool reset = strcmp(timer->_resetCondition, "NOPADDATA") == 0 && hasPadInput();
                    if (reset) {
                        timer->_downTimer = timer->_startTime;
                    }
                }
                long long left = timer->_downTimer - elapsed;
                timer->_downTimer = left;
                if (left < 0) {
                    _luaManager->runNamedChunk(timer->_callLuaFile, 0);
                    _dataList->remove(i);
                    count--;
                    i--;
                }
            }
        }
    }
}
}
}
