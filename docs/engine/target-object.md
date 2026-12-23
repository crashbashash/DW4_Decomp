# Whom a model aims at (`beTargetObj`)

`Gap::Bec::beTargetObj` answers one question for model controllers: which actor should this model aim at.
Its source is [beTargetObj.cpp](../../src/game/beTargetObj.cpp).

## State

The scene holds one target object. `beTargetObj::begin` finds it, and the scene's
`beMessenger`, through the insight and stores them in `g_targetObj` and `g_targetMessenger`.

The reflected fields hold three candidate lists:

| Field | Type | Holds |
|---|---|---|
| `_playerPosList` | `igVec3fList` | player positions |
| `_playerRamNoList` | `igIntList` | each player's RAM number, parallel to the positions |
| `_enemyPosList` | `igVec3fList` | enemy positions |

`removeAllInfos` empties the three lists (reserving storage when they have none), and `update` empties them each frame without
touching storage. The lists fill lazily: the first query after they are emptied calls
`beTargetObj::gatherPositions`, which sends a messenger group (`PLAYER` with `GETMATRIX`, or `ENEMY` with
`GETMATRIX_ACTIVE`) and appends the translation of every matrix the actors return, plus each player's
RAM number from `beMessenger::getInt`.

The result of the last query lives in file-scope globals:

| Global | Meaning |
|---|---|
| `g_targetOrigin` | the asking model's position (translation of its matrix) |
| `g_targetOriginMatrix` | the asking model's matrix, an `igMatrix44f` the file defines and its static initialiser sets to the identity at start-up |
| `g_targetOriginHeading` | yaw of the matrix's forward axis; `-100` until first asked for |
| `g_targetPosition` | the chosen target's position |
| `g_targetDistanceSq` | squared distance from origin to target |
| `g_targetRamNo` | the chosen player's RAM number; 0 for a fixed point and for the nearest enemy. For an enemy chosen by its bearing it means nothing: `findFacing` reads a list that is not there |

## Queries

`beTargetObj::selectTarget(matrix, group, mode)` records the origin, then targets the `PLAYER` or `ENEMY`
group (`beTargetObj::targetPlayer`, `beTargetObj::targetEnemy`). Mode `NEAR` picks the candidate with
the least squared distance (`beTargetObj::findNearest`); any other mode picks the one whose bearing is
closest to the origin's heading (`beTargetObj::findFacing`, angle difference folded into `[0, 2π]`). It
returns 0 when the group is unknown or has no members.

`beTargetObj::setTarget(matrix, position)` sets the origin and a fixed target position directly.

The getters `beTargetObj::getOrigin`, `beTargetObj::getOriginHeading`, `beTargetObj::getTargetPosition`,
`beTargetObj::getTargetDistanceSq` and `beTargetObj::getTargetRamNo` read that state;
`beTargetObj::getTargetBearing(offset)` returns `offset + atan2(target.x - origin.x, target.z - origin.z)`.
`beTargetObj::getPlayerCentre` averages up to four player positions; `beShadow01::updateRam` calls it.

The callers are the model controller's target-direction command (`beModelCtrl.cpp`, which passes the
entry's `_targetType` as the mode) and the player model (`beNDMWMdlPlayer2.cpp`).
