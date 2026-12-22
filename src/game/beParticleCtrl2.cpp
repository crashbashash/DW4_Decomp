#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igTransformDispatchView.h"
#include "dw4/datapump/igRandomNumberDispatchView.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beParticleCtrl2.h"
#include "dw4/game/beParticleCtrl2Info.h"
#include "dw4/game/beParticleCtrl2InfoWork.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"
#include "dw4/scenegraph/igSwitch.h"
#include "dw4/support/emptyString.h"

extern "C" int MODELCTRL_12[4];
extern "C" int GETMATRIX_5[4];
extern "C" int GENERATE_9[4];
extern "C" int SQ_ERAS_3[4];
struct Rel { static inline void go(igObject *object) {
    igObject::release(object);
} };

namespace Gap {
namespace Bec {

void beParticleCtrl2::prepare() {
    int infoCount;
    int i;
    int ramCount;
    int j;
    ::beParticleCtrl2InfoRam *ram;
    ::beParticleCtrl2Info *info;
    int infoOffset;
    int ramOffset;
    ::igObject *work;
    infoCount = _infoList->_count;
    i = 0;
    if (0 < infoCount) {
        infoOffset = 0;
        do {
            info = *(::beParticleCtrl2Info **)((char *)_infoList->_data + infoOffset);
            ((Gap::Sg::igSwitch *)info->_mainSwitch)->deactivateAllChildren();
            ((Gap::Sg::igSwitch *)info->_subSwitch)->deactivateAllChildren();
            ramCount = ((::igObjectList *)info->_ramList)->_count;
            j = 0;
            if (0 < ramCount) {
                ramOffset = 0;
                do {
                    ram = *(::beParticleCtrl2InfoRam **)((char *)((::igObjectList *)info->_ramList)->_data + ramOffset);
                    ram->_isRun = 0;
                    work = (::igObject *)ram->_work;
                    ::igObject::release(work);
                    ram->_work = 0;
                    j++;
                    ramOffset += 4;
                    ((ParticleTimer *)ram->_particleTimer)->_timeRunning = 0;
                } while (j < ramCount);
            }
            i++;
            infoOffset += 4;
        } while (i < infoCount);
    }
}
}
}

/* beParticleCtrl2InfoRam::_st0: a ram shows its switch children, runs until its end time and then hides them. */
enum ParticleState { PARTICLE_START, PARTICLE_RUN, PARTICLE_STOP };

static inline ParticleTimer *TimerOf(beParticleCtrl2InfoRam *ram) {
    return (ParticleTimer *)ram->_particleTimer;
}

static inline int StateOf(const beParticleCtrl2InfoRam *ram) {
    return ram->_st0;
}

static inline void AdvanceState(beParticleCtrl2InfoRam *ram) {
    ram->_st0 = ram->_st0 + 1;
    ram->_st3 = 0;
    ram->_st2 = 0;
    ram->_st1 = 0;
}

namespace Gap {
namespace Bec {

/* Follows the lock node's position, then steps the ram through its start, run and stop states. */
void beParticleCtrl2::updateRam(beBaseInfoRam *ramArg) {
    ::beParticleCtrl2InfoRam *ram = (::beParticleCtrl2InfoRam *)ramArg;
    ::beParticleCtrl2Info *info = (::beParticleCtrl2Info *)ram->_parentInfo;
    if (ram->_isRun != 0) {
        ::beParticleCtrl2InfoWork *work = (::beParticleCtrl2InfoWork *)ram->_work;
        if (work != 0) {
            float matrix[16];
            igMatrix44f_MakeIdentity(matrix);
            igMatrix44f_CopyMatrix(matrix, ((::igTransform *)work->_positionLockNode)->_m);
            ((igMatrix44f *)matrix)->preTranslation(*(igVec3f *)work->_positionLockOffset);
            ((igTransformDispatchView *)ram->_transform)->SetMatrix(matrix);
        }
        switch (StateOf(ram)) {
        case PARTICLE_START:
            ((Gap::Sg::igSwitch *)info->_mainSwitch)->activateChild(0);
            ((Gap::Sg::igSwitch *)info->_subSwitch)->activateChild(ram->_ramNo);
            TimerOf(ram)->_time = -1;
            TimerOf(ram)->_timeRunning = 1;
            ((igParticleAttr **)((::igAttrList *)TimerOf(ram)->_attributes)->_data)[0]->_bUseCurrentTime = 1;
            AdvanceState(ram);
            break;
        case PARTICLE_RUN:
            if (_insight->_worldTime - TimerOf(ram)->_timeBias < info->_endTimeLong) {
                break;
            }
            AdvanceState(ram);
        case PARTICLE_STOP: {
            TimerOf(ram)->_timeRunning = 0;
            ((Gap::Sg::igSwitch *)info->_subSwitch)->deactivateChild(ram->_ramNo);
            ram->_isRun = 0;
            ::igObject::release((::igObject *)ram->_work);
            ram->_work = 0;
            ::igObjectList *children = (::igObjectList *)((::igSwitch *)info->_subSwitch)->_childList;
            int count = children != 0 ? children->_count : 0;
            ::igBitMask *shown = (::igBitMask *)((::igSwitch *)info->_subSwitch)->_childMask;
            unsigned char anyShown = 0;
            for (int i = 0; i < count; i++) {
                if (((1 << (i & 31)) & ((unsigned *)shown->_data)[(unsigned)i >> 5]) != 0) {
                    anyShown = 1;
                    break;
                }
            }
            if (anyShown == 0) {
                ((Gap::Sg::igSwitch *)info->_mainSwitch)->deactivateChild(0);
            }
            break;
        }
        }
    }
}

igMetaObject *beParticleCtrl2::getInfoMeta()
{
    return beParticleCtrl2Info::getClassMeta();
}

void beParticleCtrl2::onAddRam(beBaseInfoRam *ramArg) {
    ::beParticleCtrl2InfoRam *ram = (::beParticleCtrl2InfoRam *)ramArg;
    int *name;
    int ramNo;
    ::igObject *work;

    ramNo = ram->_ramNo;
    name = (int *)((::beParticleCtrl2Info *)ram->_parentInfo)->_name;
    name = (name != 0) ? name : (int *)(&emptyString[0]);
    beMessenger_RegisterReceiver((::beMessenger *)_messenger, (::beBaseInfoRam *)ram, (const char *)&MODELCTRL_12[0], (const char *)name, ramNo);
    ram->_isRun = 0;
    work = (::igObject *)ram->_work;
    ::igObject::release(work);
    ram->_work = 0;
}

int beParticleCtrl2::onMessage(beBaseInfoRam *ramArg, beMessengerWork *workArg) {
    ::beParticleCtrl2InfoRam *ram = (::beParticleCtrl2InfoRam *)ramArg;
    ::beMessengerWork *work = (::beMessengerWork *)workArg;
    switch (beMessenger_ResolveEnumValue((::beMessenger *)_messenger, beParticleCtrl2_GetMessageEnum(), (const char *)work->_message)) {
    case 0:
        if (beMessenger_GetStringCount((::beMessenger *)_messenger) != 0) {
            float matrix[16];
            float rotationX, rotationY, rotationZ;
            int modelName = (int)(beMessenger_GetString((::beMessenger *)_messenger, 0));
            int ramNo = beMessenger_GetInt((::beMessenger *)_messenger, 0);
            igVec3f offset = beMessenger_GetVec3((::beMessenger *)_messenger, 0);
            unsigned char lockToNode = beMessenger_GetBool((::beMessenger *)_messenger, 0);
            if (beMessenger_GetVec3Count((::beMessenger *)_messenger) == 2) {
                igVec3f rotation = beMessenger_GetVec3((::beMessenger *)_messenger, 1);
                rotationY = rotation[1];
                rotationX = rotation[0];
                rotationZ = rotation[2];
                if (!(rotationY <= 6.2831855f)) {
                    rotationY = (float)(((igRandomNumberDispatchView *)_system->_random.p)->genrand() % 6144U) / 1000.0f;
                }
            } else {
                rotationX = g_vec3Zero[0];
                rotationY = g_vec3Zero[1];
                rotationZ = g_vec3Zero[2];
            }
            beMessenger_SendNamed((::beMessenger *)_messenger, (const char *)MODELCTRL_12, (const char *)modelName, ramNo, (const char *)GETMATRIX_5);
            beMessenger_GetMatrix(matrix, (::beMessenger *)_messenger, 0);
            if (lockToNode) {
                int alloc = (int)getMemoryPool();
                int a;
                if (g_useOwnerAllocator != 0) {
                    a = alloc;
                } else {
                    a = (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
                }
                igSmartPointer< ::beParticleCtrl2InfoWork> lockWork((::beParticleCtrl2InfoWork *)Gap::Bec::beParticleCtrl2InfoWork::_instantiateFromPool((igMemoryPoolView *)a));
                ::igObject *node = (::igObject *)beMessenger_GetObject((::beMessenger *)_messenger, 0);
                ::beParticleCtrl2InfoWork *held = lockWork.p;
                ::igObject::ref(node);
                Rel::go((::igObject *)held->_positionLockNode);
                held->_positionLockNode = (int)node;
                *(igVec3f *)lockWork->_positionLockOffset = offset;
                held = lockWork.p;
                ::igObject::ref(held);
                Rel::go((::igObject *)ram->_work);
                ram->_work = (int)held;
            }
            ((igMatrix44f *)matrix)->preTranslation(offset);
            if (rotationX != 0.0f) {
                ((igMatrix44f *)matrix)->preRotationRadians(rotationX, g_vec3XAxis);
            }
            if (rotationY != 0.0f) {
                ((igMatrix44f *)matrix)->preRotationRadians(rotationY, g_vec3YAxis);
            }
            if (rotationZ != 0.0f) {
                ((igMatrix44f *)matrix)->preRotationRadians(rotationZ, g_vec3ZAxis);
            }
            ((igTransformDispatchView *)ram->_transform)->SetMatrix(matrix);
        } else {
            float identity[16];
            igMatrix44f_MakeIdentity(identity);
            ((igTransformDispatchView *)ram->_transform)->SetMatrix(identity);
        }
        ram->_isRun = 1;
        ram->_st0 = 0;
        ram->_st3 = 0;
        ram->_st2 = 0;
        ram->_st1 = 0;
        break;
    case 2:
        ram->_st0 = 2;
        ram->_st3 = 0;
        ram->_st2 = 0;
        ram->_st1 = 0;
        break;
    case 1:
        beMessenger_AppendBool((::beMessenger *)_messenger, ram->_isRun);
        break;
    case 6:
        if (ram->_isRun != 0) {
            ((ParticleTimer *)ram->_particleTimer)->_timeRunning = 0;
        }
        break;
    case 7:
        if (ram->_isRun != 0) {
            ((ParticleTimer *)ram->_particleTimer)->_timeRunning = 1;
        }
        break;
    case 3:
        beMessenger_AppendString((::beMessenger *)_messenger, (const char *)GENERATE_9);
        beMessenger_AppendString((::beMessenger *)_messenger, (const char *)GENERATE_9);
        beMessenger_AppendString((::beMessenger *)_messenger, (const char *)SQ_ERAS_3);
        break;
    }
    return 1;
}
}
}
