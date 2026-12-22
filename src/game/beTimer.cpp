#include "dw4/support/reflected.h"
#include "dw4/game/beLua.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/beSystem.h"
#include "dw4/game/beTimer.h"
#include "dw4/core/igDataLists.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igObject.h"
#include <string.h>

extern "C" igMetaObject *beTimer_GetMeta(void);
extern "C" int beTimer_HasPadInput(beTimer *self);
extern "C" int NOPADDATA[4];

namespace Gap {
namespace Bec {

void beTimer::registerToInsight()
{
}

void beTimer::unRegisterFromInsight()
{
}

void beTimer::begin() {
    _system = (Gap::Bec::beSystem *)(((Gap::Insight::igInsightCore *)_insight)->getManagerByType(Gap::Bec::beSystem::getClassMeta()));
    _padManager = (Gap::Bec::bePadManager *)(((Gap::Insight::igInsightCore *)_insight)->getManagerByType(Gap::Bec::bePadManager::getClassMeta()));
    _luaManager = (beLua *)(((Gap::Insight::igInsightCore *)_insight)->getManagerByType(g_beLua_metaObject));
}

void beTimer::end()
{
}

bool beTimer::appendInfo(igInfo *info) {
    return 0;
}

void beTimer::removeAllInfos() {
    ::igObjectList *l = (::igObjectList *)_dataList.p;
    int n = l->_count;
    int i;
    ::igObject *o;
    for (i = 0; i < n; i++) {
        o = ((::igObject **)l->_data)[i];
        ::igObject::release(o);
    }
    {
        /* matching construct: block-local zero loop */
        int m = l->_count;
        int j;
        for (j = 0; j < m; j++) {
            ((::igObject **)l->_data)[j] = 0;
        }
    }
    l->_count = 0;
}
}
}

int beTimer_HasPadInput(beTimer *self) {
    int i = 0;
    bePadData *pad;
    do {
        pad = bePadManager_GetPadForPlayer((bePadManager *)self->_padManager, i);
        /* matching construct: the double negation keeps the retail sltu/xori normalisation of the first test
         * without the bool truncation the C++ front end adds to a `!= 0` comparison */
        if (!!pad->_lStk) { return 1; }
        if (pad->_button != 0) { return 1; }
        i++;
    } while (i < 4);
    return 0;
}

namespace Gap {
namespace Bec {

void beTimer::update() {
    long long old, now, delta, nv;
    int n, i, off;
    ::beTimerData *it;
    ::beTimerDataList *l;
    bool b;
    ::igObject *o;
    if (((::beTimerDataList *)_dataList.p)->_count != 0) {
        old = _oldWorldTime;
        now = ((::igInsightCore *)_insight)->_worldTime;
        delta = now - old;
        _oldWorldTime = now;
        if (beSystem_IsRunning((::beSystem *)_system) != 0) {
            n = ((::beTimerDataList *)_dataList.p)->_count;
            i = 0;
            if (n > 0) {
                do {
                    off = i * 4;
                    it = ((::beTimerData **)((::beTimerDataList *)_dataList.p)->_data)[i];
                    if (it->_resetCondition != 0) {
                        b = strcmp((const char *)it->_resetCondition, (const char *)&NOPADDATA[0]) == 0 && beTimer_HasPadInput((::beTimer *)this) != 0;
                        if (b) {
                            it->_downTimer = it->_startTime;
                        }
                    }
                    nv = it->_downTimer - delta;
                    it->_downTimer = nv;
                    if (nv < 0) {
                        beLua__RunNamedChunk((beLua *)_luaManager, (const char *)it->_callLuaFile, 0);
                        l = (::beTimerDataList *)_dataList.p;
                        o = ((::igObject **)l->_data)[i];
                        ::igObject::release(o);
                        List_RemoveWordAt((::igDataList *)l, i);
                        n--;
                        i--;
                        ((int *)l->_data)[l->_count] = 0;
                    }
                    i++;
                } while (i < n);
            }
        }
    }
}
}
}

igMetaObject *beTimer_GetMeta(void)
{
    return Gap::Bec::beTimer::getClassMeta();
}
