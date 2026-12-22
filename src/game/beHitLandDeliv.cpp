#include "dw4/support/reflected.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/game/beHitLandDeliv.h"
#include "dw4/game/beHitLandDelivInfo.h"
#include "dw4/game/beMessenger.h"
#include "dw4/maths/igMatrix44f.h"
#include <math.h>

enum beHitLandDelivMessage {
    HITWALL,
    HITWALLFULL,
    HITFLOORCHECK,
    HITFLOORADJUST,
    HITFLOOR
};

namespace Gap {
namespace Bec {

void beHitLandDeliv::prepare()
{
}

igMetaObject *beHitLandDeliv::getInfoMeta()
{
    return beHitLandDelivInfo::getClassMeta();
}

void beHitLandDeliv::onAddRam(beBaseInfoRam *ramArg)
{
    _messenger->registerReceiverFromInfo((beBaseInfoRam *)ramArg, "HITLANDDELIVER");
}

void beHitLandDeliv::updateRam(beBaseInfoRam *ram)
{
}
}
}

static inline float *TransformMatrix(Gap::Bec::beHitLandDelivInfoRam *ram)
{
    return ((igTransform *)ram->_transform.p)->_m;
}

/* The ray settings every HITLANDMODEL check takes after its vectors. */
static inline void AppendRayRange(beHitLandDeliv *self, Gap::Bec::beHitLandDelivInfoRam *ram)
{
    ((Gap::Bec::beMessenger *)self->_messenger)->appendFloat(ram->_halfWidth);
    ((Gap::Bec::beMessenger *)self->_messenger)->appendFloat(ram->_upRange);
    ((Gap::Bec::beMessenger *)self->_messenger)->appendFloat(ram->_downRange);
    ((Gap::Bec::beMessenger *)self->_messenger)->appendInt(ram->_checkFlag);
}

/* Whether the last wall check touched a wall, kept as 1 or 0 in _pos.x. */
static inline void AppendTouching(beHitLandDeliv *self, Gap::Bec::beHitLandDelivInfoRam *ram)
{
    if (ram->_pos[0] == 0.0f) {
        ((Gap::Bec::beMessenger *)self->_messenger)->appendInt(0);
    } else {
        ((Gap::Bec::beMessenger *)self->_messenger)->appendInt(1);
    }
}

static inline void SetTouching(Gap::Bec::beHitLandDelivInfoRam *ram, unsigned char hitWall)
{
    igVec3f touching;
    if (hitWall == 1) {
        touching.set(1.0f, 0.0f, 0.0f);
    } else {
        touching.set(0.0f, 0.0f, 0.0f);
    }
    ram->_pos = touching;
}

namespace Gap {
namespace Bec {

int beHitLandDeliv::onMessageText(beBaseInfoRam *ramArg, const char *message)
{
    ::beHitLandDeliv *self = (::beHitLandDeliv *)this;
    Gap::Bec::beHitLandDelivInfoRam *ram = (Gap::Bec::beHitLandDelivInfoRam *)ramArg;
    unsigned kind = _messenger->resolveEnumValue((igMetaEnum *)(beHitLandDelivInfo_GetMessageEnum()), message);
    switch (kind) {
    case HITWALL: {
        unsigned char hitWall = 0;
        igVec3f position;
        igMatrix44f_GetTranslation(TransformMatrix(ram), (float *)&position);
        if (ram->_oldPos[0] != position[0] || ram->_oldPos[2] != position[2]) {
            _messenger->selectGroup("HITLANDMODEL");
            _messenger->appendVec3(igVec3f(position));
            igVec3f direction(position[0] - ram->_oldPos[0], 0.0f, position[2] - ram->_oldPos[2]);
            float inv = 1.0f / sqrtf(direction[0] * direction[0] + direction[1] * direction[1] + direction[2] * direction[2]);
            direction[0] *= inv;
            direction[1] *= inv;
            direction[2] *= inv;
            _messenger->appendVec3(igVec3f(direction));
            AppendRayRange(self, ram);
            AppendTouching(self, ram);
            _messenger->dispatchSelected("CHECKWALL");
            if (_messenger->getBoolCount() != 0) {
                hitWall = _messenger->getBool(0);
            } else {
                hitWall = 0;
            }
            SetTouching(ram, hitWall);
        }
        unsigned char moved = 0;
        unsigned char wallHit = 0;
        if (_messenger->getVec3Count() != 0) {
            if (hitWall == 1) {
                moved = true;
                wallHit = moved;
                float *matrix = TransformMatrix(ram);
                igMatrix44f_SetTranslation(matrix, _messenger->getVec3(0).vec);
            }
            ram->_oldPos = _messenger->getVec3(0);
        }
        _messenger->resizeBool(3);
        _messenger->setBool(0, moved);
        _messenger->setBool(1, wallHit);
        _messenger->setBool(2, 0);
        break;
    }
    case HITWALLFULL: {
        igVec3f position;
        igMatrix44f_GetTranslation(TransformMatrix(ram), (float *)&position);
        _messenger->selectGroup("HITLANDMODEL");
        _messenger->appendVec3(igVec3f(position));
        _messenger->appendVec3(igVec3f(position));
        AppendRayRange(self, ram);
        AppendTouching(self, ram);
        _messenger->dispatchSelected("CHECKWALLFULL");
        unsigned char hitWall;
        if (_messenger->getBoolCount() != 0) {
            hitWall = _messenger->getBool(0);
        } else {
            hitWall = 0;
        }
        SetTouching(ram, hitWall);
        unsigned char moved = 0;
        unsigned char wallHit = 0;
        if (_messenger->getVec3Count() != 0) {
            if (hitWall == 1) {
                moved = true;
                wallHit = moved;
                float *matrix = TransformMatrix(ram);
                igMatrix44f_SetTranslation(matrix, _messenger->getVec3(0).vec);
            }
            ram->_oldPos = _messenger->getVec3(0);
        }
        _messenger->resizeBool(3);
        _messenger->setBool(0, moved);
        _messenger->setBool(1, wallHit);
        _messenger->setBool(2, 0);
        break;
    }
    case HITFLOOR:
    case HITFLOORCHECK: {
        igVec3f position;
        igMatrix44f_GetTranslation(TransformMatrix(ram), (float *)&position);
        _messenger->selectGroup("HITLANDMODEL");
        _messenger->appendVec3(igVec3f(position));
        AppendRayRange(self, ram);
        _messenger->dispatchSelected("CHECKLAND");
        unsigned char landed = 0;
        unsigned char floorHit = 0;
        unsigned char landPosOK = 0;
        igVec3f floor;
        if (_messenger->getBoolCount() < 3 || _messenger->getVec3Count() < 1) {
            floor.set(0.0f, -1.0f, 0.0f);
        } else {
            floor = _messenger->getVec3(0);
            landed = _messenger->getBool(0);
            floorHit = _messenger->getBool(1);
            landPosOK = _messenger->getBool(2);
        }
        if (floor[1] < 1.0f) {
            igVec3f current;
            igMatrix44f_GetTranslation(TransformMatrix(ram), (float *)&current);
            if (current[1] < 0.0f) {
                ram->_landPos.set(floor[0], 0.0f, floor[2]);
                ram->_oldPos.set(floor[0], 0.0f, floor[2]);
                ram->_landPosOK = 1;
                landed = 1;
                floorHit = 1;
            } else {
                ram->_landPosOK = 0;
                landed = 1;
                floorHit = 0;
            }
        } else {
            ram->_landPos = floor;
            ram->_oldPos = floor;
            ram->_landPosOK = landPosOK;
        }
        _messenger->resizeBool(2);
        _messenger->setBool(0, landed);
        _messenger->setBool(1, floorHit);
        if (kind != HITFLOOR) {
            break;
        }
    }
    case HITFLOORADJUST:
        if (ram->_landPosOK) {
            igMatrix44f_SetTranslation(TransformMatrix(ram), ram->_landPos.vec);
        }
        break;
    default:
        return 0;
    }
    return 1;
}
}
}
