#include "dw4/support/reflected.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/game/beTargetObj.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/listAppend.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igMathConstants.h"
#include <math.h>
#include <string.h>


/* The scene's one target object, and the messenger it asks the actors through. */
extern "C" {
Gap::Bec::beTargetObj *g_targetObj;
Gap::Bec::beMessenger *g_targetMessenger;

/* The last target query: where it was asked from, and what it found. */
igVec3f g_targetOrigin;
float g_targetOriginHeading;
igMatrix44f g_targetOriginMatrix;
igVec3f g_targetPosition;
float g_targetDistanceSq;
int g_targetRamNo;
}

#define TARGET_HEADING_UNSET -100.0f
#define TWO_PI 6.2831855f


namespace Gap {
namespace Bec {

void beTargetObj::registerToInsight() {
    _insight->schedule(this);
}

void beTargetObj::unRegisterFromInsight() {
    _insight->unschedule(this);
}

void beTargetObj::begin() {
    g_targetObj = (beTargetObj *)_insight->getManagerByType(_Meta);
    g_targetMessenger = (beMessenger *)_insight->getManagerByType(beMessenger::getClassMeta());
}

void beTargetObj::end() {
}

bool beTargetObj::appendInfo(igInfo *info) {
    return 0;
}

void beTargetObj::removeAllInfos() {
    _playerPosList->removeAll();
    _playerPosList->setCapacity(0);
    _playerRamNoList->removeAll();
    _playerRamNoList->setCapacity(0);
    _enemyPosList->removeAll();
    _enemyPosList->setCapacity(0);
}

void beTargetObj::update() {
    _playerPosList->removeAll();
    _playerRamNoList->removeAll();
    _enemyPosList->removeAll();
}

/* Sends `message` to the actor group and appends the translation of every matrix the actors answer
 * with to `positions`, and each actor's RAM number to `ramNos` when given. */
void beTargetObj::gatherPositions(igVec3fList *positions, igIntList *ramNos, char *group, char *message) {
    g_targetMessenger->sendGroup(group, message);
    int count = g_targetMessenger->getMatrixCount();
    for (int i = 0; i < count; i++) {
        igVec3f position;
        igMatrix44f matrix = g_targetMessenger->getMatrix(i);
        igMatrix44f_GetTranslation(matrix.m, position.vec);
        appendTo(positions, position);
        if (ramNos != 0) {
            ramNos->append(g_targetMessenger->getInt(i));
        }
    }
}

/* The candidate closest to `from`. */
void beTargetObj::findNearest(igVec3fList *positions, igIntList *ramNos, igVec3f *from, igVec3f *outPosition, float *outDistanceSq, int *outRamNo)
{
    int ramNo;
    int count;
    int i;
    float dx, dy, dz, distanceSq, best, px, py, pz, bestX, bestY, bestZ;

    ramNo = 0;
    count = positions->_count;
    for (i = 0; i < count; i++) {
        const igVec3f *p = &positions->getArray()[i];
        px = p->vec[0];
        py = p->vec[1];
        pz = p->vec[2];
        dy = from->vec[1] - py;
        dx = from->vec[0] - px;
        dz = from->vec[2] - pz;
        distanceSq = dx * dx + dy * dy + dz * dz;
        if (i == 0 || !(best <= distanceSq)) {
            best = distanceSq;
            bestX = px;
            bestY = py;
            bestZ = pz;
            if (ramNos) ramNo = ramNos->get(i);
        }
    }
    outPosition->vec[0] = bestX;
    outPosition->vec[1] = bestY;
    outPosition->vec[2] = bestZ;
    *outDistanceSq = best;
    *outRamNo = ramNo;
}

/* The candidate whose bearing from `from` lies closest to the origin's heading. */
void beTargetObj::findFacing(igVec3fList *positions, igIntList *ramNos, igVec3f *from, igVec3f *outPosition, float *outDistanceSq, int *outRamNo)
{
    int ramNo;
    int count;
    int i;
    float heading, best, px, py, pz, bestX, bestY, bestZ, turn, dx, dy, dz;

    heading = getOriginHeading();
    count = positions->_count;
    for (i = 0; i < count; i++) {
        const igVec3f *p = &positions->getArray()[i];
        px = p->vec[0];
        py = p->vec[1];
        pz = p->vec[2];
        turn = atan2f(px - from->vec[0], pz - from->vec[2]) - heading;
        if (turn < 0.0f) turn = -turn;
        while (turn > TWO_PI) turn -= TWO_PI;
        if (i == 0 || !(best <= turn)) {
            best = turn;
            bestX = px;
            bestY = py;
            bestZ = pz;
            ramNo = ramNos->get(i);  /* the original has no null test: enemies come without a list */
        }
    }
    outPosition->vec[0] = bestX;
    outPosition->vec[1] = bestY;
    outPosition->vec[2] = bestZ;
    dy = from->vec[1] - bestY;
    dx = from->vec[0] - bestX;
    dz = from->vec[2] - bestZ;
    *outDistanceSq = dx * dx + dy * dy + dz * dz;
    *outRamNo = ramNo;
}

/* The mean position of the players, gathering them first if none are held. */
int beTargetObj::getPlayerCentre(float *out)
{
    int count, i;

    if (g_targetObj->_playerPosList->_count == 0) {
        g_targetObj->gatherPositions(g_targetObj->_playerPosList,
                                    g_targetObj->_playerRamNoList, "PLAYER", "GETMATRIX");
        if (g_targetObj->_playerPosList->_count == 0) return 0;
    }
    out[0] = g_vec3Zero[0];
    out[1] = g_vec3Zero[1];
    out[2] = g_vec3Zero[2];
    count = g_targetObj->_playerPosList->_count;
    for (i = 0; i < count; i++) {
        const igVec3f *p = &g_targetObj->_playerPosList->getArray()[i];
        out[0] += p->vec[0];
        out[1] += p->vec[1];
        out[2] += p->vec[2];
    }
    switch (count) {
    case 0:
    case 1:
        break;
    case 2:
        out[0] /= 2.0f;
        out[1] /= 2.0f;
        out[2] /= 2.0f;
        break;
    case 3:
        out[0] /= 3.0f;
        out[1] /= 3.0f;
        out[2] /= 3.0f;
        break;
    case 4:
        out[0] /= 4.0f;
        out[1] /= 4.0f;
        out[2] /= 4.0f;
        break;
    }
    return 1;
}

unsigned char beTargetObj::targetPlayer(float *from, int nearest)
{
    float nearFrom[3];
    float facingFrom[3];

    if (_playerPosList->_count == 0) {
        gatherPositions(_playerPosList,
                                    _playerRamNoList, "PLAYER", "GETMATRIX");
        if (_playerPosList->_count == 0) {
            return 0;
        }
    }
    if (nearest != 0) {
        nearFrom[0] = from[0];
        nearFrom[1] = from[1];
        nearFrom[2] = from[2];
        findNearest(_playerPosList, _playerRamNoList,
                                (igVec3f *)nearFrom, &g_targetPosition, &g_targetDistanceSq, &g_targetRamNo);
    } else {
        facingFrom[0] = from[0];
        facingFrom[1] = from[1];
        facingFrom[2] = from[2];
        findFacing(_playerPosList, _playerRamNoList,
                               (igVec3f *)facingFrom, &g_targetPosition, &g_targetDistanceSq, &g_targetRamNo);
    }
    return 1;
}

unsigned char beTargetObj::targetEnemy(float *from, int nearest)
{
    float nearFrom[4];
    float facingFrom[4];

    if (_enemyPosList->_count == 0) {
        gatherPositions(_enemyPosList, (igIntList *)0, "ENEMY",
                                    "GETMATRIX_ACTIVE");
        if (_enemyPosList->_count == 0) {
            return 0;
        }
    }
    if (nearest != 0) {
        nearFrom[0] = from[0];
        nearFrom[1] = from[1];
        nearFrom[2] = from[2];
        findNearest(_enemyPosList, (igIntList *)0, (igVec3f *)nearFrom,
                                &g_targetPosition, &g_targetDistanceSq, &g_targetRamNo);
    } else {
        facingFrom[0] = from[0];
        facingFrom[1] = from[1];
        facingFrom[2] = from[2];
        findFacing(_enemyPosList, (igIntList *)0, (igVec3f *)facingFrom,
                               &g_targetPosition, &g_targetDistanceSq, &g_targetRamNo);
    }
    return 1;
}

/* Targets a member of `group` ("PLAYER" or "ENEMY") as seen from `matrix`: the nearest one when
 * `mode` is "NEAR", otherwise the one most nearly ahead. */
unsigned char beTargetObj::selectTarget(float *matrix, const char *group, const char *mode)
{
    igVec3f origin;
    igVec3f playerFrom;
    igVec3f enemyFrom;
    int nearest;

    igMatrix44f_CopyMatrix(g_targetOriginMatrix.m, matrix);
    igMatrix44f_GetTranslation(matrix, (float *)&origin);
    g_targetOrigin[0] = origin[0];
    g_targetOrigin[1] = origin[1];
    g_targetOrigin[2] = origin[2];
    g_targetOriginHeading = TARGET_HEADING_UNSET;
    nearest = strcmp(mode, "NEAR") == 0;
    if (strcmp(group, "PLAYER") == 0) {
        playerFrom[0] = origin[0];
        playerFrom[1] = origin[1];
        playerFrom[2] = origin[2];
        return g_targetObj->targetPlayer((float *)&playerFrom, nearest);
    }
    if (strcmp(group, "ENEMY") == 0) {
        enemyFrom[0] = origin[0];
        enemyFrom[1] = origin[1];
        enemyFrom[2] = origin[2];
        return g_targetObj->targetEnemy((float *)&enemyFrom, nearest);
    }
    return 0;
}

/* Makes `position` the target as seen from `matrix`, with no RAM number. */
unsigned char beTargetObj::setTarget(float *matrix, float *position)
{
    float origin[3];
    float dx, dy, dz;

    igMatrix44f_GetTranslation(matrix, origin);
    g_targetOrigin[0] = origin[0];
    g_targetOrigin[1] = origin[1];
    g_targetOrigin[2] = origin[2];
    igMatrix44f_CopyMatrix(g_targetOriginMatrix.m, matrix);
    g_targetOriginHeading = TARGET_HEADING_UNSET;
    g_targetPosition[0] = position[0];
    g_targetPosition[1] = position[1];
    g_targetPosition[2] = position[2];
    dy = origin[1] - position[1];
    dx = origin[0] - position[0];
    dz = origin[2] - position[2];
    g_targetRamNo = 0;
    g_targetDistanceSq = dx * dx + dy * dy + dz * dz;
    return 1;
}

igVec3f *beTargetObj::getOrigin()
{
    return &g_targetOrigin;
}

/* The yaw of the origin matrix's forward axis, worked out on first use after each query. */
float beTargetObj::getOriginHeading()
{
    float forward[4];

    if (g_targetOriginHeading == TARGET_HEADING_UNSET) {
        igVec3f_TransformVector(forward, g_vec3ZAxis.vec, g_targetOriginMatrix.m);
        g_targetOriginHeading = atan2f(forward[0], forward[2]);
    }
    return g_targetOriginHeading;
}

igVec3f *beTargetObj::getTargetPosition()
{
    return &g_targetPosition;
}

float beTargetObj::getTargetDistanceSq()
{
    return g_targetDistanceSq;
}

/* The target's bearing from the origin, plus `offset`. */
float beTargetObj::getTargetBearing(float offset)
{
    return offset + atan2f(g_targetPosition[0] - g_targetOrigin[0], g_targetPosition[2] - g_targetOrigin[2]);
}

int beTargetObj::getTargetRamNo()
{
    return g_targetRamNo;
}
}
}
