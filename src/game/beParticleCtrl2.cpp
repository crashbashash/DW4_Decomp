#include "dw4/attrs/igParticleAttr.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beParticleCtrl2.h"
#include "dw4/game/beParticleCtrl2Info.h"
#include "dw4/game/beParticleCtrl2InfoRam.h"
#include "dw4/game/beSystem.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include "dw4/game/stateSteps.h"
#include "dw4/maths/igMath.h"

namespace Gap {
namespace Bec {

void beParticleCtrl2::prepare() {
    int infoCount = _infoList->getCount();
    for (int i = 0; i < infoCount; i++) {
        beParticleCtrl2Info *info = (beParticleCtrl2Info *)_infoList->get(i);
        info->_mainSwitch->deactivateAllChildren();
        info->_subSwitch->deactivateAllChildren();
        int ramCount = info->_ramList->getCount();
        for (int j = 0; j < ramCount; j++) {
            beParticleCtrl2InfoRam *ram = (beParticleCtrl2InfoRam *)info->_ramList->get(j);
            ram->_isRun = 0;
            ram->_work = 0;
            ram->_particleTimer->_timeRunning = 0;
        }
    }
}

/* beParticleCtrl2InfoRam::_st0: a ram shows its switch children, runs until its end time and then hides them. */
enum ParticleState { PARTICLE_START, PARTICLE_RUN, PARTICLE_STOP };

/* matching construct: read and moved on in place, or by one inline call less, updateRam is 8 to 24 bytes shorter */
static inline int StateOf(const beParticleCtrl2InfoRam *ram) {
    return ram->_st0;
}

static inline void AdvanceState(beParticleCtrl2InfoRam *ram) {
    nextState(ram);
}

/* Follows the lock node's position, then steps the ram through its start, run and stop states. */
void beParticleCtrl2::updateRam(beBaseInfoRam *ramArg) {
    beParticleCtrl2InfoRam *ram = (beParticleCtrl2InfoRam *)ramArg;
    beParticleCtrl2Info *info = (beParticleCtrl2Info *)ram->_parentInfo;
    if (ram->_isRun) {
        beParticleCtrl2InfoWork *work = ram->_work;
        if (work != 0) {
            igMatrix44f matrix;
            matrix = work->_positionLockNode->_m;
            matrix.preTranslation(work->_positionLockOffset);
            ram->_transform->setMatrix(&matrix);
        }
        switch (StateOf(ram)) {
        case PARTICLE_START:
            info->_mainSwitch->activateChild(0);
            info->_subSwitch->activateChild(ram->_ramNo);
            ram->_particleTimer->_time = -1;
            ram->_particleTimer->_timeRunning = 1;
            ((igParticleAttr *)ram->_particleTimer->_attributes->get(0))->_bUseCurrentTime = 1;
            AdvanceState(ram);
            break;
        case PARTICLE_RUN:
            if (_insight->_worldTime - ram->_particleTimer->_timeBias < info->_endTimeLong) {
                break;
            }
            AdvanceState(ram);
        case PARTICLE_STOP: {
            ram->_particleTimer->_timeRunning = 0;
            info->_subSwitch->deactivateChild(ram->_ramNo);
            ram->_isRun = 0;
            ram->_work = 0;
            igNodeList *children = info->_subSwitch->_childList;
            int count = children != 0 ? children->getCount() : 0;
            igBitMask *shown = info->_subSwitch->_childMask;
            bool anyShown = false;
            for (int i = 0; i < count; i++) {
                if (shown->isOn(i)) {
                    anyShown = true;
                    break;
                }
            }
            if (anyShown == 0) {
                info->_mainSwitch->deactivateChild(0);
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
    beParticleCtrl2InfoRam *ram = (beParticleCtrl2InfoRam *)ramArg;
    int ramNo = ram->_ramNo;
    const char *name = ram->_parentInfo->getName();
    _messenger->registerReceiver(ram, "MODELCTRL", name, ramNo);
    ram->_isRun = 0;
    ram->_work = 0;
}

/* A random turn, in thousandths of a radian: a little less than a full one. */
#define RANDOM_TURN 6144U

/* GENERATE starts the particles: at a model's place, moved and turned by the vectors, following it when the truth value says so; or, without a
 * model's name, at the origin. SQ_ERAS takes them away at once. */
bool beParticleCtrl2::onMessage(beBaseInfoRam *ramArg, beMessengerWork *work) {
    beParticleCtrl2InfoRam *ram = (beParticleCtrl2InfoRam *)ramArg;
    switch (_messenger->resolveEnumValue(getMessageMetaEnum(), work->_message)) {
    case GENERATE:
        if (_messenger->getStringCount() != 0) {
            float rotationX, rotationY, rotationZ;
            const char *modelName = _messenger->getString(0);
            int ramNo = _messenger->getInt(0);
            igVec3f offset = _messenger->getVec3(0);
            bool lockToNode = _messenger->getBool(0);
            if (_messenger->getVec3Count() == 2) {
                igVec3f rotation = _messenger->getVec3(1);
                rotationY = rotation[1];
                rotationX = rotation[0];
                rotationZ = rotation[2];
                if (!(rotationY <= 2.0f * IGPIf)) { /* more than a full turn asks for a random one */
                    rotationY = (float)(_system->_random->getNumber() % RANDOM_TURN) / 1000.0f;
                }
            } else {
                rotationX = g_vec3Zero[0];
                rotationY = g_vec3Zero[1];
                rotationZ = g_vec3Zero[2];
            }
            _messenger->sendNamed("MODELCTRL", modelName, ramNo, "GETMATRIX");
            igMatrix44f matrix = _messenger->getMatrix(0);
            if (lockToNode) {
                igSmartPointer<beParticleCtrl2InfoWork> lockWork = beParticleCtrl2InfoWork::_instantiateRefFromPool(userPool(this));
                beModelCtrlNode2 *node = (beModelCtrlNode2 *)_messenger->getObject(0);
                beParticleCtrl2InfoWork *held = lockWork;
                held->_positionLockNode = node;
                lockWork->_positionLockOffset = offset;
                ram->_work = lockWork;
            }
            matrix.preTranslation(offset);
            if (rotationX != 0.0f) {
                matrix.preRotationRadians(rotationX, g_vec3XAxis);
            }
            if (rotationY != 0.0f) {
                matrix.preRotationRadians(rotationY, g_vec3YAxis);
            }
            if (rotationZ != 0.0f) {
                matrix.preRotationRadians(rotationZ, g_vec3ZAxis);
            }
            ram->_transform->setMatrix(&matrix);
        } else {
            igMatrix44f identity;
            ram->_transform->setMatrix(&identity);
        }
        ram->_isRun = 1;
        setState(ram, PARTICLE_START);
        break;
    case SQ_ERAS:
        setState(ram, PARTICLE_STOP);
        break;
    case ISRUN:
        _messenger->appendBool(ram->_isRun);
        break;
    case ONFREEZE:
        if (ram->_isRun) {
            ram->_particleTimer->_timeRunning = 0;
        }
        break;
    case OFFREEZE:
        if (ram->_isRun) {
            ram->_particleTimer->_timeRunning = 1;
        }
        break;
    case GETSEQNAMELIST:
        _messenger->appendString("GENERATE");
        _messenger->appendString("GENERATE");
        _messenger->appendString("SQ_ERAS");
        break;
    }
    return 1;
}
}
}
