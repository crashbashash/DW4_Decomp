#include "dw4/game/beMessenger.h"
#include "dw4/game/beTargetObj.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/game/listAppend.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMath.h"
#include <math.h>
#include <string.h>


/* The scene's one target object, and the messenger it asks the actors through. */
extern "C" {
beTargetObj *g_targetObj;
beMessenger *g_targetMessenger;

/* The last target query: where it was asked from, and what it found. */
igVec3f g_targetOrigin;
float g_targetOriginHeading;
igMatrix44f g_targetOriginMatrix;
igVec3f g_targetPosition;
float g_targetDistanceSq;
int g_targetRamNo;
}

#define TARGET_HEADING_UNSET -100.0f
#define TWO_PI (2.0f * IGPIf)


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

/* Takes none of the infos the insight offers its managers: it asks the models where they are when a target is needed. */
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
        matrix.getTranslation(position);
        appendTo(positions, position);
        if (ramNos != 0) {
            ramNos->append(g_targetMessenger->getInt(i));
        }
    }
}

/* The candidate closest to `from`. */
void beTargetObj::findNearest(igVec3fList *positions, igIntList *ramNos, igVec3f from, igVec3f *outPosition, float *outDistanceSq, int *outRamNo)
{
    float best;
    igVec3f bestPosition;
    int ramNo = 0;
    int count = positions->getCount();
    for (int i = 0; i < count; i++) {
        igVec3f position = positions->get(i);
        float distanceSq = from.distance2(position);
        if (i == 0 || !(best <= distanceSq)) {
            best = distanceSq;
            bestPosition = position;
            if (ramNos != 0) ramNo = ramNos->get(i);
        }
    }
    *outPosition = bestPosition;
    *outDistanceSq = best;
    *outRamNo = ramNo;
}

/* The candidate whose bearing from `from` lies closest to the origin's heading. A bug of the original: the turn is not taken the
 * shorter way round, so a candidate straight ahead can count as nearly a full circle away. */
void beTargetObj::findFacing(igVec3fList *positions, igIntList *ramNos, igVec3f from, igVec3f *outPosition, float *outDistanceSq, int *outRamNo)
{
    igVec3f bestPosition;
    int ramNo;
    float heading = getOriginHeading();
    float best;
    int count = positions->getCount();
    for (int i = 0; i < count; i++) {
        igVec3f position = positions->get(i);
        float turn = atan2f(position[0] - from[0], position[2] - from[2]) - heading;
        if (turn < 0.0f) turn = -turn;
        while (turn > TWO_PI) turn -= TWO_PI;
        if (i == 0 || !(best <= turn)) {
            best = turn;
            bestPosition = position;
            ramNo = ramNos->get(i);  /* A bug of the original: enemies come without a list, and it is not tested. */
        }
    }
    *outPosition = bestPosition;
    *outDistanceSq = from.distance2(bestPosition);
    *outRamNo = ramNo;
}

/* The mean position of the players, gathering them first if none are held. */
bool beTargetObj::getPlayerCentre(igVec3f &out)
{
    if (g_targetObj->_playerPosList->getCount() == 0) {
        g_targetObj->gatherPositions(g_targetObj->_playerPosList, g_targetObj->_playerRamNoList, "PLAYER", "GETMATRIX");
        if (g_targetObj->_playerPosList->getCount() == 0) return 0;
    }
    out = g_vec3Zero;
    int count = g_targetObj->_playerPosList->getCount();
    for (int i = 0; i < count; i++) {
        out += g_targetObj->_playerPosList->get(i);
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

bool beTargetObj::targetPlayer(igVec3f from, int nearest)
{
    if (_playerPosList->getCount() == 0) {
        gatherPositions(_playerPosList, _playerRamNoList, "PLAYER", "GETMATRIX");
        if (_playerPosList->getCount() == 0) return 0;
    }
    if (nearest != 0) {
        findNearest(_playerPosList, _playerRamNoList, from, &g_targetPosition, &g_targetDistanceSq, &g_targetRamNo);
    } else {
        findFacing(_playerPosList, _playerRamNoList, from, &g_targetPosition, &g_targetDistanceSq, &g_targetRamNo);
    }
    return 1;
}

bool beTargetObj::targetEnemy(igVec3f from, int nearest)
{
    if (_enemyPosList->getCount() == 0) {
        gatherPositions(_enemyPosList, 0, "ENEMY", "GETMATRIX_ACTIVE");
        if (_enemyPosList->getCount() == 0) return 0;
    }
    if (nearest != 0) {
        findNearest(_enemyPosList, 0, from, &g_targetPosition, &g_targetDistanceSq, &g_targetRamNo);
    } else {
        findFacing(_enemyPosList, 0, from, &g_targetPosition, &g_targetDistanceSq, &g_targetRamNo);
    }
    return 1;
}

/* Targets a member of `group` ("PLAYER" or "ENEMY") as seen from `matrix`: the nearest one when
 * `mode` is "NEAR", otherwise the one most nearly ahead. */
bool beTargetObj::selectTarget(const igMatrix44f &matrix, const char *group, const char *mode)
{
    igVec3f origin;
    g_targetOriginMatrix = matrix;
    matrix.getTranslation(origin);
    g_targetOrigin = origin;
    g_targetOriginHeading = TARGET_HEADING_UNSET;
    int nearest = strcmp(mode, "NEAR") == 0;
    if (strcmp(group, "PLAYER") == 0) return g_targetObj->targetPlayer(origin, nearest);
    if (strcmp(group, "ENEMY") == 0) return g_targetObj->targetEnemy(origin, nearest);
    return 0;
}

/* Makes `position` the target as seen from `matrix`, with no RAM number. */
bool beTargetObj::setTarget(const igMatrix44f &matrix, const igVec3f &position)
{
    igVec3f origin;
    matrix.getTranslation(origin);
    g_targetOrigin = origin;
    g_targetOriginMatrix = matrix;
    g_targetOriginHeading = TARGET_HEADING_UNSET;
    g_targetPosition = position;
    g_targetDistanceSq = origin.distance2(position);
    g_targetRamNo = 0;
    return 1;
}

igVec3f *beTargetObj::getOrigin()
{
    return &g_targetOrigin;
}

/* The yaw of the origin matrix's forward axis, worked out on first use after each query. */
float beTargetObj::getOriginHeading()
{
    if (g_targetOriginHeading == TARGET_HEADING_UNSET) {
        igVec3f forward;
        forward.transformVector(g_vec3ZAxis, g_targetOriginMatrix);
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
