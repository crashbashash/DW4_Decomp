# The player's model: pad, attacks, guard (`beNDMWMdlPlayer`)

`beNDMWMdlPlayer` (kind `KIND_PLAYER`, messenger name `PLAYER`) is the model controller of a
player's Digimon. It is a [model controller](model-controller.md)
with its own answers for the pad, the combo waits, `GENERATE` and the events that close the status panel ([beNDMWMdlPlayer.cpp](../../src/game/beNDMWMdlPlayer.cpp)). Its per-player state is a `beNDMWMdlPlayerInfoWork`, held as the `_work` of the
ram's `ONE` record (`beModelCtrlInfoRamData`).

## Pad

`updateControl` reads the pad of the ram's player (`bePadManager::getPadForPlayer`):

- **Stick.** A direction (`_lStk`, 1–15) arms one of eight turn-attack timers
  (`g_stickTurnAttackSlot`, -1 for none) with `g_turnAttackTimerStart` (30) and counts every
  running timer down; all eight running marks the next attack as `SQ_ATCK2`. The stick angle plus
  the camera's yaw becomes `_targetDirection[1]`, and `_keyInput` says the stick is held.
- **Guard and body attack** (outside the main lobby). Pressing `0x8000` outside `SQ_JUMP` sets the
  key event `SQ_GUARD`; holding it runs `_bodyAtkSt0` through release, push, release and a second
  push in the same direction within 15 frames (`_bodyAtkTimer`), which sets `SQ_ATCK3`.
- **Panel buttons** (not in `SQ_JUMP` or `SQ_FALL`). With the status panel open it asks
  `NDMWPANEL ISCHECK`: a closed answer clears `_isPanel`, a chosen item sets `SQ_ITEM`, a chosen
  technique sets the `SQ_WAZA` label (`beModelCtrl::setSeqLabel`) and key event. Otherwise
  `0x2000` jumps, `0x1000` opens `GENEEMGHEAL`, and with the panel closed `0x400`, `0x800` and
  `0x200` open `GENERATEITEM`, `GENERATEWAZA` and `GENERATESTAT`.
- **Attack** (`0x4000`). In the main lobby it adds a `Set` hit box (`beModelCtrlHITBOX`, kind
  60000) to the sub-command. Elsewhere, unless `DROPITEM ACTION1` takes the button, it attacks
  once the `ATDELAY` timer has expired: `SQ_ATCK1` (or `SQ_ATCK2`, clearing the turn timers), then
  restarts the timer from the player's `ATTACKDELAY` (frames at 60 per second) and shows its level
  on the `i_stpnl05` panel model as `SQ_DLTM01`–`SQ_DLTM13` (`g_attackDelaySeqNames[(delay - 22) / 4]`).
- **Status window** (`0x8` pressed alone, stick idle): `SUBWND STATUS GENERATE`, or the `CURSOR_NG`
  sound while a panel runs.

## Combo wait check

`beModelCtrl::updateWaitCheck` follows `_wCheckName` and hands the names it does not know to `beNDMWMdlPlayer::onWaitCheck`. `Atck01` asks `ACTION ISCOMEND` each frame; when the
action ends it clears the name and either runs the next commands (`beModelCtrl::runCommands`) or,
if the attack button was released during the wait, returns to `SQ_WAIT`. `Atck02` returns to
`SQ_WAIT` as soon as the button is released and runs the commands when the action ends; `Atck03`
runs them once the button is released.

## GENERATE

`onGenerate` creates the info work (`_isPlayer`, `_directionLimiter` (0, 7, 0)) and its eight-entry
`_turnAtkTimer` list. Without a position in the message it asks `PLAYERPOINT GETMATRIX` for the
start matrix. It then takes the player record from `GAMERAM GETPLAYER`: `_hp` and `_mHp` hold the
`HP`/`MHP` records; a zero `HP` refills `HP` and `MP` from `MHP` and `MMP`; `UPDATA` and `DOWNDATA`
are reset; a player not yet in use (`ISUSE`) is started with `GAMERAM GAMESTART` and its default
name (`g_defaultPlayerNames`), and its `BASE_ISUSE` flags set. A `POWERSOCKETNAME` sends a delayed
`PLAYERARMS GENERATE`. `RECALCPLAYER` follows, then the HUD: the level (`lvnm`), the HP meter and
number (`hpmt`, `hpnm`) and the MP meter and number (`mpmt`, `mpnm`). On the stages in
`g_metalStageNames` it sends itself `SETMETAL`; on those in `g_mainLobbyStageNames` it sets
`_isMainLobby`.

## Player-number badge

While the sequence is `SQ_WAIT`, `onSequenceChange` sends
`MODELCTRL <info name> SETEFFECT i_pcnumic SQ_OPENP<n> 480.0 <0,10,0> true true`: the badge
appears after 480 frames (about 8 s) of waiting. If the panel is open and the sequence is one of
`PanelCloseSeqList` (`SQ_SDMG`, `SQ_MDMG`, `SQ_LDMG`, `SQ_DDMG`, `SQ_DEAD`, `SQ_SLEP`, `SQ_STUN`),
it closes the panel (`NDMWPANEL REMOVE`).
