# What the files set, and what stays from before

A new object in the game gets its first values in one of two ways: the code makes it, or a file brings it. The two ways do not give the same values, and the source shows only the first. Whoever reads `setDefault(1)` for a field and starts it with 1 is wrong when the object comes from a stage's file.

The second half is about the opposite case: an object is used again, and some fields still hold what they had.

## Two ways to start

| | Made by the code | Read from a file |
| --- | --- | --- |
| First | every field 0 | every field 0 |
| Then | lists and sub-objects the class owns are made; each field takes the default of its registration (`setDefault`); `initDefaults` | the fields the file has are read |
| Last | `userInstantiate(false)` | `userAllocateFields(false)`, `userResetFields(false)`, `userInstantiate(true)` |
| Code | `igObject::constructDerived` | `igObject::constructDerivedFromFile`, `igObject::finishConstructDerivedFromFile` ([igObject.inc](../../src/engine/core/igObject.inc)) |

So for an object from a file:

- **No default of the registration counts.** What the file says counts, and it says something for every field that is stored.
- **A field that is not stored is 0**, whatever its default, unless one of the three hooks sets it. Not stored are the fields with `_persistent = 0` in the registration. None of the game's own classes declares such a field with a default other than 0.
- Of the game's own classes that files bring, three do something in a hook: `ParticleArray::userResetFields` fills in the size of a particle if it is 0, and `beNumVerData` and `beSvPs2McImage128k` make their corners and their buffer in `userInstantiate` only when the object is *not* from a file.

## The table of all fields

[`data/file-values.tsv`](../../data/file-values.tsv) has every field of every class of `Gap::Bec` that a file on the disc brings: how many objects and files, what the code would start the field with, in how many objects the file says something else, and the values with their number or their range.

```sh
python3 scripts/igb_values.py DIR beGeneraterInfoRam beSoundData     # DIR: the folder with NDMW.IGB, NDMW.AFS, AREA.AFS
python3 scripts/igb_values.py DIR --write                            # the whole table again
```

It counts all files of both archives, not only one of each stage: 98 stages, three generator files for each stage that has any, and the language files, of which there are several of each. Of the 465 classes files bring 159, with 873 stored fields. In 437 of them at least one object differs from the code, in 318 every object does.

Two things the table cannot show. A list the class makes for itself counts as the same even when the file's has entries. And the start values are those of the registration, without what a hook adds, such as the flag 2 that `igTransform::userInstantiate` sets.

## Does it run from the start: `_isRun`

`beBaseInfoRam::_isRun` is **true** by default in the code. In the files it depends on what the ram is for:

| Rams of | True in the file | False in the file | Afterwards |
| --- | --- | --- | --- |
| `beGeneraterInfo` (groups of enemies, boxes) | **732** | 9,564 | kept |
| `beModelCtrlInfo` (models) | 0 | **99,673** | kept: every model is free until a `GENERATE` |
| `beSelectCtrlInfo` (menu cursors) | 0 | 3,281 | kept |
| `beCameraCtrlInfo` | 152, the cameras by areas | 176, those of scenes | kept |
| `beWeaponInfo` | 0 | 296 | kept; `beWeapon` does not look at it |
| `beAction2Info`, `beParticleCtrl2Info`, `beNDMWPanelWazaInfo`, `beNDMWStatusInfo` | all | 0 | set to false when the manager takes them (`onAddRam`) |
| all others | all | 0 | kept |

What goes wrong with the default instead:

- **All generators true:** 9,564 groups begin at once that a script should start.
- **All generators false:** the 732 never come, because no script has to send them a `START`. They are in 51 of the 243 generator files: 636 `GENE-`, 39 `GWCS-`, 24 `GBOX-`, 21 `GBRL-` and 12 `GCKZ-`. Most of them (636) then wait for a player to come near (`_startModeStr` `radar`), 96 begin at once (`direct`).
- **Models true:** no enemy, shot or item finds a place, since `FIND_SPACE` and a message to "any free one" look for a ram with `_isRun` false (`beMessenger::dispatchSelected`). And `beModelCtrl::updateRam` reads the state object of a model that has none.

`beBaseInfoManager::update` calls `updateRam` for every ram, running or not. Whether `_isRun` matters is up to the manager: generators, models, actions, particles, cursors, cameras, the technique panel, the status screen and the material areas look at it, the others do not.

## Other values that are not the code's

Every object of the class unless a number is given.

| Class and field | Code | Files |
| --- | --- | --- |
| `beBaseInfo::_ramList`, its length | 0 | how many can be there at once; 0 for `beLuaInfo` and most `beShadow01Info` |
| `beHitLandDelivInfoRam::_checkFlag` | 0 | 2051 (10,710), 11 (1,866), 7 (224), 3 (20) |
| `beHitLandDelivInfoRam::_halfWidth` | 3 | 0.5 to 20; other than 3 in 11,120 of 12,820 |
| `beModelCtrlInfoDataHit::_isHitPlayerBullet`, `_isHitPlayerTalk`, `_isHitEnemyBullet` | false | true in 503, 152 and 56 of 931 |
| `beSelectCtrlInfoRamData::_maxSelect` | 0 | 1, 2, 4, 7, 9 or 12 |
| `beSelectCtrlInfoRamData::_isTateSelect` | false | true in 2,929 of 3,281 |
| `beNumberCtrlInfoRam::_maxValue` | 0 | 99, 999, 9,999 or 99,999: a larger number is cut to it |
| `beMeterCtrlOneData::_maxValueF`, `_addMaxValueF` | 0 | 100 and 1: with 0 the bar never moves |
| `beMeterCtrlOneData::_isZeroSupp`, `beMeterCtrlNode::_isMeter` | false | true |
| `beMeterCtrlOneData::_nonZeroTimeL`, `_nonMaxTimeL` | 0 | 16,666,667 and 1,983,333,373 |
| `beSoundData::_type`, `_fnameIdx` | -1 | 1 to 4, and 0 to 19 |
| `beSoundData::_channel` | 1 | 2 in 329 of 8,855 |
| `beSoundInfo::_baseVolume`, `_sndfVolume`, `_dataType` | 0, 0, none | -30, 75, `sfp` |
| `beCriFxInfo::_reverb` | -1 | 0, 1, 2, 3 or 4 |
| `ParticleArray::_loopTime` | true | false in 2,618 of 2,717 |
| `ParticleArray::_particleLifeEnd` | 1 | 0.13 to 3; other than 1 in 1,534 |
| `ParticleTimer::_timeRunning` | true | false in 24 of 11,511 |
| `beParticleCtrl2Info::_endTimeLong` | 0 | 129,999,995 to 3,000,000,000 |
| `beLoadingNode::_startTime`, `_loop1Time`, `_loop2Time` | 333,333,333, 2,000,000,000, 4,000,000,000 | 16,666,666, 1,666,666,666, 4,666,666,666 in 644 of 686 ([the card's clock](stage-loading.md#the-cards-clock)) |
| `beBkColorInfo::_rgba` | 0 | 13 colours |
| `beLOA::_range`, `_maxAlpha`, `_addAlpha` | 0 | 14,400 or 10,000, 0.4 or 0.8, 0.01 |
| `beMatCtrlSearch::_matNO` | 0 | -1 to 34; other than 0 in 1,909 of 2,132 |
| `beAction2Data::_comList` | made | none in one object of each of 177 files |

The data proper, such as texts, places, sequences and hit boxes, is in the files as a matter of course and is left out here. The [generators'](../systems/enemy-spawn-system.md#the-data) fields have a page of their own.

What every file leaves at 0, though the running game fills it in: `_ramNo` and `_st0` to `_st3` of all rams, and all `_work`.

## What stays when something starts again

### When a manager takes an info

`beBaseInfoManager::appendInfo` sets `_parentManager`, `_parentInfo`, `_ramNo` (the place in the list) and `_st0` to `_st3` (0). It leaves alone:

- `_isRun`, which is why the file's value counts;
- `_dataList`, `_work` and everything a derived class adds, unless its `onAddRam` sets it.

### Generators

`beGenerater::onMessageText` and `beGenerater::updateRam` ([beGenerater.cpp](../../src/game/beGenerater.cpp)):

| | `_isRun` | `_work` | `_st0` | `_st1` | Timers |
| --- | --- | --- | --- | --- | --- |
| `START` without a `_work` | true, only if `_st0` is 0 | stays (none) | stays | stays | stay |
| `START` with a `_work` | stays | stays; `_isFreeze` false | stays | stays | stay |
| `STOP` | stays | `_isFreeze` true, if it has one | stays | stays | stay |
| `RESET` | false | dropped | 0 | 0 | **stay** |
| `RESTART` | true | dropped | **stays** | 0 | **stay** |
| the end, all dead | false | dropped | 1 | 0 | none left |

What follows from it:

- After the end `_st0` is 1, so `START` does nothing. `RESTART` begins again all the same, since the steps count in `_st1`.
- `STOP` to a generator that has no `_work` yet is lost: one that runs and waits for the first living player begins all the same.
- With `_work` goes everything about the round: the players counted, how many are left, which place is next, both freezes, and the list of living enemies. **The enemies themselves stay**; the generator no longer knows them, so they drop nothing and nobody waits for their death.
- The timer `BOOT_TIMER` of a generator with the start mode `timer` goes on through a `RESET`. The next start then waits only for the rest. There are 6 such generators. `GENE_TIMER` is set anew with the first group.
- A generator holds its enemies by their ram and takes one for dead when that ram's `_isRun` is false. If another generator of the same enemy takes the ram before the first has looked, the first takes the new enemy for its own.

### Models

`beModelCtrl::onMessageText` ([beModelCtrl.cpp](../../src/game/beModelCtrl.cpp)). `REMOVE` hides the model, ends its effects, drops `_work` and all timers, and sets `_isRun` to false. `GENERATE` sets `_isRun`, `_st0` to `_st3` and, in the `onGenerate` of each kind, a new `_work`. HP, invulnerability, labels of sequences, the AI's state, control and what it rides on are in `_work` and start anew.

Not in `_work`, and so left from the last use:

- **The place and the turn**, the matrix of `beModelCtrlInfoRamData::_node`. `beModelCtrl::generate` sets what the message has. With one vector it moves the model and **keeps the turn**: a dropped item starts with the turn the last one in that ram had, since `beGenerater::dropItemsForDead` sends only a place. With no vector and no matrix it keeps both. A player is the exception and gets the stage's starting point.
- **The speed of the animation**, `beModelCtrlNode2::_timeScale`. Only `ONFREEZE` (0) and `OFFREEZE` (1) of `beAction2` set it, and `OFFREEZE` only while the model is there. A model removed while frozen keeps 0 for its next use.
- **The distance of the coarsest level of detail**, if the model goes after `SETLODHIGH` and before `RESETLODHIGH`: the old value was in `_work`. No script and no function sends `SETLODHIGH`.
- `beMeterCtrlOneData::_hp` and `_mHp` of a bar tied to a model with `SETMODELHP` are not let go when the model is. The bar keeps the last HP, and `SETPERCENT` does nothing to it.

`GENERATE` to a model that is **already running** does not clean up first: its timers and effects are not ended, and `beAction2` does not start a sequence again that is the present one. Senders avoid it by asking for a free ram.

### Particles, cursors, cameras and others

| What | Set at a new start | Left alone |
| --- | --- | --- |
| Particles, `beParticleCtrl2::onMessage` `GENERATE` | place, `_isRun`, state; `_work` only when they follow a model | `_work` of a ram still running: it goes on following the old model. `ParticleTimer::_timeBias`, which is set when they are next drawn |
| Cursor, `beSelectCtrl::onMessageText` `GENERATE` | `_isRun`, state, a new `_work`, `_selectNo` (0 or the message's) | after closing, `_selectNo`: it is the answer |
| Cameras, `SETBOXCAMERA` and `SETDEMOCAMERA` | `_isRun` of every camera; the state of those by areas with the first, of the scene named with the second | the state of the cameras by areas when `SETDEMOCAMERA` names a scene that is not there and they run on. `ENABLE` and `DISABLE` set only `_isRun` |
| Material areas `PAUSE`, `RESTART` | `_isRun` | who stands where and which scripts are switched off: both as before the pause |
| Status screen `GENERATE` | `_isRun`, state, which window, for whom | |
| A timer started again, `beBaseInfoRam::startTimer` | time, end, last frame | `_svBeforTime`: the first step it reports is wrong. `_timeScale`: one started while frozen stands still |

### What the running game writes into the file's objects

These last until the stage is read again: which children of a switch are shown (`SWITCHCTRL`, `SHOWMAT`, `SHOWPOLYGON`), the colours of a light (`beLightCtrl` `SETCOLOR`), a bar's `_maxValueF` (`SETMAXVALUE`), and the settings `beShadow01::appendInfo` gives the shadow.

## What stays when the stage changes

The managers live as long as the game. `removeAllInfos` of each drops the infos, and with them everything the stage's files brought; most managers also run their `prepare`, which clears a few fields. What a manager has besides keeps its value into the next stage:

| Field | |
| --- | --- |
| `beNDMWGameRam::_commonDataList`, `_playerDataListList` | the game itself: [story flags, players, items](game-ram.md) |
| `bePoint01::_pointNo` | the entrance at which the players appear. `SETGENERATEPOS` sets it before the change; without it the last one counts again |
| `beSound::_currentBGM` | the name of the music. `PLAY` with the same name does nothing, so music that nobody stops goes on across a change |
| `beGenerater::_isPerfectDrop` | whether every enemy drops something. Only `PERFECTDROP` sets it, and no script sends that |
| `beModelCtrl::_isDebugHitBox`, `beMatCtrl::_isLuaCallDisp`, `beCameraCtrl::_debugZoom` | displays for the developers |

And what does **not** stay:

- `beMessenger` drops its receivers and **all delayed messages**, and its clock is no longer stopped.
- `beLua` drops the interpreter: a script's global variables end with the stage ([scripts](lua-loading-ownership.md)).
- `beTimer` drops the scripts' timers, `beTargetObj` its lists.
- `beDemoManager` drops its scenes, but not at once while it is in the middle of its update.

## Open questions

- Other fields that a manager's `prepare` leaves alone and that were not followed to their next use: `_cameraNowFrame`, `_savePos`, `_isPosChange` of `beCameraCtrl`; `_fontIdx`, `_condition00`, `_condition01`, `_history` of `beFont`; `_resetTrgTime` of `beNDMWStageCtl`; the choices held by `beNDMWLogo`, `beNDMWTitle2`, `beNDMWLoadIntf2` and `beNDMWSaveIntf`.
- Whether a model is ever removed while it is frozen, and whether a generator ever takes another's enemy for its own.
