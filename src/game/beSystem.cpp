#include "dw4/core/igResource.h"
#include "dw4/game/beSystem.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/game/beMemoryPool.h"
#include <string.h>
#include "dw4/core/igArkCore.h"
#include "dw4/game/beTime.h"


namespace Gap {
namespace Bec {

/* Hands the system to the insight scheduler unless it already holds it. */
void beSystem::registerToInsight()
{
    _insight->schedule(this);
}

/* Takes the system back out of the insight scheduler when it holds it. */
void beSystem::unRegisterFromInsight()
{
    _insight->unschedule(this);
}

/* Activates the system with the ndmw.igb boot scene queued as the next stage, the resource's
 * per-directory memory pool assignments off and the ndmw allocators behind its memory pools. */
void beSystem::begin()
{
    _isFirstTime = false;
    _isActive = true;
    _nextStage = "ndmw.igb";
    _bootDirectory = 0;
    igResource::_asynchronousLoadingThreadStackSize = 100000;
    igIGBResource->_useMemoryPoolAssignmentsState = 0;
    igIGBResource->setObjectMemoryPool(poolFor(this, kIGMemoryPoolHandleUser0));
    igIGBResource->setDataMemoryPool(poolFor(this, kIGMemoryPoolHandleUser0));
    igIGBResource->setTemporaryMemoryPool(poolFor(this, kIGMemoryPoolHandleTemporary));
}

void beSystem::end()
{
}

/* The system takes none of the infos the insight core offers its managers. */
bool beSystem::appendInfo(igInfo *info)
{
    return 0;
}

/* The system has no infos to let go of. But the stage is gone, so isRunning() says no until update() has had its next turn, and the
 * managers that ask it stand still. */
void beSystem::removeAllInfos()
{
    _isFirstTime = 1;
}

/* Once per frame: sample the insight clock into the frame delta, then drive
 * the stage-directory handshake.  A pending _nextStage retargets the
 * resource's allocators (the ndmw.igb boot scene gets its own selector),
 * requests the directory for that name and is cleared.  Once the directory has finished loading, each of its infos is
 * offered to the insight core and the directory is released.  Finally the
 * first-frame flag is cleared while the system is active. */
void beSystem::update()
{
    long long now = _insight->_worldTime;
    _frameTimeL = now - _svWorldTimeL;
    _frameTimeF = (float)_frameTimeL / NANOSECONDS_PER_FRAME;
    _svWorldTimeL = now;
    if (_nextStage != 0 || _bootDirectory != 0) {
        if (_nextStage != 0) {
            if (strcmp(_nextStage, "ndmw.igb") == 0) {
                igIGBResource->setObjectMemoryPool(poolFor(this, kIGMemoryPoolHandleUser0));
                igIGBResource->setDataMemoryPool(poolFor(this, kIGMemoryPoolHandleUser0));
            } else {
                igIGBResource->setObjectMemoryPool(userPool(this));
                igIGBResource->setDataMemoryPool(userPool(this));
            }
            igIGBResource->enableAsynchronousLoading();
            _bootDirectory = igIGBResource->load(_nextStage);
            _nextStage = 0;
        } else if (_bootDirectory != 0) {
            if (igIGBResource->isLoadFinished(_bootDirectory)) {
                igInfoList *infos = _bootDirectory->_infoList;
                for (int i = 0; i < infos->getCount(); i++) {
                    _insight->appendInfo(infos->get(i));
                }
                igIGBResource->unload(_bootDirectory->_name);
                _bootDirectory = 0;
                igIGBResource->disableAsynchronousLoading();
            }
        } else {
            /* Unreachable: entering the handshake needs _nextStage or _bootDirectory set. */
            _stageName = 0;
            _bootDirectory = 0;
        }
    }
    if (_isActive && _isFirstTime) {
        _isFirstTime = 0;
    }
}

/* Active and past its first frame: the gate every manager checks before updating. */
bool beSystem::isRunning()
{
    return (_isActive & !_isFirstTime) != 0;
}
}
}
