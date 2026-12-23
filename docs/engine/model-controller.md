# Models: sequences, commands, hit boxes (`beModelCtrl`)

How a model in the game moves, animates and hits things: `beModelCtrl` ([beModelCtrl.cpp](../../src/game/beModelCtrl.cpp)) and the classes that derive from it, such as the
[player](mdl-player.md) and the enemies. Each running model is a `beBaseInfoRam`; its state is a `beModelCtrlInfoWork` in the record `ONE`.

## Sequences and commands

A model's info holds **sequences**, named `SQ_...`. A sequence is a list of commands, and one of them runs at a time. Its commands start one after the other until one of them holds:

| Command | Does | Holds |
| --- | --- | --- |
| `CTRL` | hands the model over to walking, waiting, or a test whether it still lives; switches the falling test | no |
| `ACTION` | plays the [action](model-actions.md) of that name | no |
| `MOVE`, `MOVEEX`, `MOVERL`, `PDMOVE` | start a movement | no |
| `HITBOX` | adds a hit box, below | no |
| `MUTEKI` | makes the model invulnerable for some frames; also switches the wall and floor tests | no |
| `LABELCTRL`, `LUACALL`, `AIMAP` | jump by label, run a script or note one for a later hit, choose a movement map | no |
| `MSGBOX` | nothing | no |
| `LABEL` | marks a place; the walk passes the first one and stops at the next | yes, except the first |
| `WCHECK` | waits, below | yes |
| `JUMP` | sends the model the name of another sequence | the old list ends |

A command of any other class hangs the game: the walk neither runs it nor steps over it.

A new sequence starts by a message with its name. `onMessageText` takes 33 other messages first ([below](#messages)); whatever is none of them is a
sequence. `REMOVE` is sent when the sequence `SQ_ERAS` is reached.

A movement, an action and a hit box go on by themselves after their command. That is why a sequence needs `WCHECK`:

| `WCHECK` | Goes on when |
| --- | --- |
| `TurnY`, `Landing` | the vertical movement is over |
| `Moving` | the model has stopped moving |
| `Rotation` | the model has stopped turning |
| `Action` | the action answers `ISCOMEND` |
| another name | the derived class decides, in `onWaitCheck`. The base does nothing, so an unknown name waits for ever |

The logo shows the interplay. Its model `j_startlogo` (entry 620 of `AREA.AFS`) has:

```
SQ_OPEN:  ACTION OPEN;  WCHECK Action; JUMP SQ_WAIT
SQ_CLOSE: ACTION CLOSE; WCHECK Action; JUMP SQ_ERAS
SQ_WAIT:  (empty)
```

`scripts/modelctrl_dump.py` prints the sequences and actions of a pack.

## Each frame

`updateRam` runs in this order: key and AI control, the derived class's `onUpdateRam`, movement, a carrying floor, the wait, invulnerability, the sub-commands, and last the wall and floor
test. So a movement that ends in a frame lets a waiting sequence go on in the same frame.

- A model has four movements at a time. Each turns or moves its matrix by itself.
- A model with a locked position is not moved. It follows another node, a recorded path or a bone of another model.
- The wall and floor test is sent to the [hit and land checks](hit-land.md). A conveyor, quicksand or slippery floor is one of the carrying floors (`beModelCtrlInfoRideOn2` to `4`), created by `SETCONVEYOR`,
  `SETQUICKSAND` and `SETSLIPPEDFLOOR`.
- AI is either a map (`AIM`), or homing (`AIH`). A homing bullet of kind `KIND_EBULLET` looks for the nearest `PLAYER`, every other for the nearest `ENEMY`.
- A script sees the model through the `g_mdl...` globals, which `callLua` sets for the call. The script is `<function>_<info>.lua`.

`generateFromParent` places a model on another one. Bullets and effects use it in place of `generate`: it asks the parent for its matrix and adds an offset and a rotation in radians.

## Sub-commands

Hit boxes, effects and sounds may start later than their command and last several frames. They wait in a `beModelCtrlSubCom` ([beModelCtrlSC.cpp](../../src/game/beModelCtrlSC.cpp)), which
starts each at its `_startFrame` and removes it when it is done. Changing the sequence stops them all; an effect goes on when its `_isSeqDead` is not set.

- **Hit box.** Each frame up to its end it takes a box in the model's space and asks one group whether it is hit, with the message `CHKBULLET`. The number in the data chooses the group:

  | `_kind / 10000` | Mode | Group |
  | --- | --- | --- |
  | 6 | 1 | `HITPLAYERTALK` |
  | 7, 8, and 0 from kind 1000 on | 2 | `HITENEMYBULLET` |
  | the rest | 0 | `HITPLAYERBULLET` |

  A hit runs the script noted by a `LUACALL` with the mode `BHit`. The debug drawing is still called, but its function is empty.
- **Effect.** Asks for a free model of the name and generates it at the place. Stopping sends it to `SQ_ERAS`.
- **Sound.** Plays, and lowers the volume when it is stopped.

## The model's node

A model hangs in the scene under a `beModelCtrlNode2`. When the scene is drawn, `beModelCtrlNode2::traverse` pushes the node's matrix, its own time, and the attributes that override
colour, texture and blending, and takes them back after the children. The node's time is the clock times `_timeScale` plus `_timeBias`, so a model can be slowed down or stopped alone.

`beMeterCtrlNode` draws its children once for each entry of a list, moved a little each time: this makes the digits of a number.

## Shared menu models

The title and the menus use models that several windows share, through `beNDMWLoadIntf2ComMdlCtrl`. `start`, `play` and `close` send a sequence at once. With the wait flag they also note it, and
`poll` removes from the notes what is over: an opening when its sequence has changed, a closing when the model no longer runs.

`poll` starts with the newest note and stops at the first that is not over. An older one that is over stays noted until then.

## Messages

| Purpose | Messages |
| --- | --- |
| life | `GENERATE`, `GENERATE_NDSP`, `REMOVE`, `ISRUN`, `GETINFONAME`, `GETINFONAME_RUN` |
| place | `SETMATRIX`, `MOVETRANS`, `GETMATRIX`, `GETMATRIX_ALL`, `GETMATRIX_ACTIVE`, `GETTRCDATA` |
| sequence | `SETLABEL`, `ISSEQNAME`, `GETSEQNAMELIST`, `SETEFFECT`, `SETSOUND` |
| hits | `CHKBULLET`, `ONHITBULLETBOX`, `OFHITBULLETBOX`, `GETHP`, `SETHP`, `GETRECNO`, `ACTION1` |
| control | `ONCTRL`, `OFCTRL`, `ONFREEZE`, `OFFREEZE`, `SETLODHIGH`, `RESETLODHIGH` |
| floors | `SETCONVEYOR`, `SETQUICKSAND`, `SETSLIPPEDFLOOR` |

Derived classes get their turn through virtual functions: `onGenerate`, `onControlOff`, `onFreeze`, `onRemove`, `onErase`, `onSequenceChange`, `onAction1`, and `onPreMessage` before all of them.

## Open questions

- What the kinds of homing do with the distance and position they read.
- Whether the players or the enemies fire the hit boxes of mode 0 and 2. The groups are named after who is hit.
