# A stage's cameras

How a stage's camera is read from its pack, the stage projection, and the runtime camera controller's layout.

## Composing a stage's camera

A stage's camera is found by composing a camera node's ancestor chain and inverting the result.
The order is child x parent, leaf leftmost, in the row-vector convention.

stag0102's chain, root first:

| Node | Transform |
| --- | --- |
| `igSwitch` | identity |
| `igTransform` | translation (0, 1, 0) |
| `igTransform` | translation (0, -5, 0), rotation about X with rows (1, 0, 0), (0, 0.57358, -0.81915), (0, 0.81915, 0.57358) |
| `igTransform` | translation (0, 0, 130) |
| `igCamera` | `cameraShape00` |

This composes to (0, 102.490, 74.565). Parent x child gives (0, -4.43, 129.18) and frames 3 of 702 live placements, where
child x parent frames 389. Summing the translations, (0, -4, 130), is wrong because the hierarchy rotates the later offset.
All geometry lying on one side of the camera plane proves nothing, since that holds trivially for a camera above the stage.

## The stage projection

The stage projection is a row-major perspective matrix with m[0]=1.9444, m[5]=2.7778, m[10]=-1.0690, m[11]=-1,
m[14]=-20.6897: a vertical field of view of 39.60 degrees (2*atan(1/m[5]), 0.6912 rad) and m[0]/m[5] = 448/640, the 640x448
framebuffer.

To find one in a RAM dump, scan for a 4x4 with m[3]=m[7]=m[15]=0, m[1]=m[2]=m[4]=m[6]=m[8]=m[9]=m[12]=m[13]=0, m[11]=-1,
m[0]>0, m[5]>0, m[14]<0. That gives 48 candidates over four parameter sets, and the aspect picks the game's.

w = -z, so the camera looks down -Z and a point in front has negative view-space z. Getting that sign wrong makes almost
nothing appear on screen.

Framing alone does not identify a camera: any sufficiently distant camera with a narrow field of view frames everything, so
only the combination with a projection of the framebuffer's aspect discriminates. stag0102's pack camera with this projection
puts 389 of 702 live placements on screen.

## The authored stage camera

The stage camera is the first `igCamera` in node order whose composed world is not the identity: a graph-path-root camera has
no ancestors, so its world is the identity and it must be skipped. The view is the inverse of that world, fov 0.6912 rad,
aspect 0.7 * width / height.

That is the pack's authored camera, not the gameplay view: on stag0101 it does not reproduce the live frame, and the gameplay
view is the inverse of the live eye world matrix. Passing an identity world as the view gives a smear.

## The runtime controller

`beCameraCtrl` ([source](../../src/game/beCameraCtrl.cpp)) moves the camera in the game. A stage has a **box camera**, which follows the players, and may have **demo cameras** for scenes.

The box camera sends GETMATRIX to the PLAYER group and averages the player positions. When the average moves, it looks
for the first box (`_geometryList` entries 1..n, the bound's corners from `igAABox::getCorner`) holding it; a new box
starts a `beCameraMode` on the viewer (`beCameraMode::_instantiateFromPool`, `beCameraMode::setCameraPath`,
`igViewManager::setViewMode`) and the eye and interest transforms (entry 0 of `_eyePosList`/`_intPosList`) blend from
the saved matrices to the new box's entry over 120 frames under the CAMHOKAN timer: translations by `igVec3f::lerp`,
rotations through `igQuaternionf::setMatrix`, `igQuaternionf::lerp` and `igMatrix44f::setQuaternion`. The demo camera starts its
`_cameraPath` once and plays it for `_endTime`.

A shake is a `beCameraCtrlInfoRamShake` (`SHK`) in the ram's data list. Each frame offsets the eye and interest
positions by `_value` times the entries of `g_cameraShakeOffsetX`/`g_cameraShakeOffsetY` picked by the current digit
of `_moveCode`; the SHAKEONE timer (`_oneTime` frames at 60 per second) steps `_movePoint`, and the SHAKEALL timer
(`_endTime` frames) restores the saved positions and removes the shake.

`beCameraCtrl::getMsgActionMetaEnum` names its 15 messages. SHOWPOLYGON and HIDEPOLYGON set or clear the box switch's child mask
(`igBitMask::setAll`, `igBitMask::clearAll`); SETBOXCAMERA and SETDEMOCAMERA pick which info runs (the box camera stops
while a demo camera of the given name exists); SHAKE creates the shake; ONFREEZE/OFFREEZE set the mode's `_isFreeze`.
The DBGZOOM messages step `_debugZoom` by 0.2.

## Open questions

- `beCameraCtrl::enableDebugZoom` and `igViewerSceneInfoManager::debugZoomOut` are empty in retail; their names come from
  the DBGZOOM messages that call them.
- `igCamera::activate` and `igCamera::deactivate` are named from use (medium confidence): the camera
  modes call them when they start and stop. Both are empty on PS2 and nothing overrides them. The GameCube and Xbox builds have an `igDOFCamera` subclass whose `_shader` is an
  `igDOFShader`; it overrides the first to set the shader's `_bEnabled` and load it with the camera's `_blurriness`,
  `_focusDistance`, field of view and clip planes, and the second to clear `_bEnabled`. The spelling is inferred from
  that behaviour; `Enable`/`Disable` would fit it equally.
