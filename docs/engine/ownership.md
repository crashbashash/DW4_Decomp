# Who owns what, and when it is freed

Which object keeps which alive, what ends with a stage, and which pointers are not counted and could therefore outlive what they point at. Read it before you write the game anew in a language where ownership has to be said.

The parts have pages of their own: [how an object is born and dies](objects-and-metadata.md), [the pools](memory-pools.md), [lists and strings](lists-and-strings.md), [loading a stage](stage-loading.md), [scripts](lua-loading-ownership.md).

## The rules

- **An object lives as long as somebody counts it.** Every object has a reference count, and the release that brings it to 0 frees it at once. There is no garbage collection, and nothing is freed "at the end of the frame".
- **A member is either counted or bare.** `igSmartPointer<T>` ([igSmartPointer.h](../../include/dw4/core/igSmartPointer.h)) takes a reference and gives it back. A plain `T *` does neither. The engine's own description of a class says which it is: of 1,283 members that refer to an object, 136 are not counted.
- **Lists count what they hold**, if they are lists of objects. The lists named `igNonRefCounted…List` and the lists of plain values do not.
- **Two objects that count each other never die by themselves.** The game has one such pair, a menu window and its child windows ([below](#dangerous-places)).
- **Names instead of pointers.** Models, their effects, bullets, hits and weapons refer to one another by the name of an info and a number, and the [messenger](messenger.md) finds the receiver at each send. When the other one is gone, nobody answers or `_isRun` is false. This is why so few bare pointers are dangerous.
- **A pool owns memory, not objects.** No pool is emptied at a stage change. Objects are released one by one, and afterwards `User1` gives unused memory back (`trim`).

Three layers carry nearly everything in a stage:

| Layer | Class | Made by | Lives |
| --- | --- | --- | --- |
| info | a child of `beBaseInfo` | the stage's files | until the stage ends |
| ram, the running copies of an info | a child of `beBaseInfoRam` | the same files, a fixed number for each info | as long as its info, which holds it in `_ramList` |
| work, what one running copy needs | for models a `beModelCtrlInfoWork`, `beModelCtrlInfoRamData::_work` | the message `GENERATE` | until `REMOVE` |

So a model that dies does not free its ram. The ram stays, says `_isRun` = false, and is used again for the next one. No info and no ram is taken away while a stage runs.

## What a stage change does

The [frame loop](engine-boot.md#the-loop) ends when `beSystem::_isStageLoop` is 0, always after a whole frame. Then `igStandaloneViewer::clearScene` ([GameMain.cpp](../../src/game/GameMain.cpp)) does this:

1. `igInsightCore::removeAllInfos` ([igInsightCore.inc](../../src/engine/insight/igInsightCore.inc)) goes through the managers in the order they were registered and has each give up what it holds.
2. It empties the core's own list of infos. **Every info that came from a file is in that list too, so infos and rams die only here**, after the last manager.
3. The scene's traversal and the drawing context are reset, which drops the last drawn attributes and vertex arrays.
4. The pools for animation states and bones are made anew.
5. `User1` is trimmed.

The 63 managers in their order, read from the lobby in memory:

| Group | Managers |
| --- | --- |
| viewer | `igViewerSceneInfoManager` (scene, cameras, textures), `igViewerDataPumpManager`, `igActorManager`, `igMovieManager` |
| base | `beSystem`, `be`, `beMessenger`, `beCri`, `beFileListInfoManager`, `bePadManager`, `beStaticInfoCtl`, `beDBManager`, `beLua`, `beDemoManager` |
| shared parts | `beBkColor`, `beSound`, `beSeCtl`, `beLayerCtl`, `beFont`, `beMovie`, `beSaveUtil`, `beWaterPlain`, `beChangePosTransform`, `beHitLandModel`, `beHitLandDeliv`, `beSelectCtrl`, `beMeterCtrl`, `beTargetObj`, `beAction2`, `beWeapon`, `beCameraCtrl`, `beShadow01`, `beGenerater`, `bePoint01`, `beMatCtrl`, `beActionStarter`, `beParticleCtrl2`, `beSwitchCtrl`, `beLightCtrl`, `beNumberCtrl`, `beTextureCtrl`, `beTimer` |
| the game, all `beNDMW…` | `AfsSetup`, `StageCtl`, `PanelWaza`, `Logo`, `Title2`, `LoadCtrl2`, `LoadIntf2`, `SaveCtrl`, `SaveIntf`, `GameRam`, `Status` |
| models, all `beNDMWMdl…` | `Player2`, `PBullet`, `EBullet`, `Object`, `Item`, `Effect`, `MapBase`, `MapCursor`, `Player`, `Enemy` |

What a manager does in its turn:

- **Most of them** (`beBaseInfoManager::removeAllInfos`, [beBaseInfoManager.cpp](../../src/game/beBaseInfoManager.cpp)): `prepare` drops the manager's own things, every ram's `_parentInfo` and `_parentManager` become 0, the list of infos is emptied, and the manager is no longer updated.
- `beMessenger` forgets receivers, remembered selections, arguments and delayed messages. From here on no message arrives any more, so no manager after it can call another one's objects through it. The next message or info makes its memory anew.
- `beLua` drops the scripts and closes the Lua state.
- `beDemoManager` drops its scenes. If one of its scenes is just being played, it only notes the wish and does it when the update is done.
- `beCri` turns the reverb off and frees the sound banks.
- `beNDMWGameRam` drops only its pointers to the database. The players' records stay.
- `beSystem`, `bePadManager`: nothing that they own.

**What outlives a stage:** the managers, the players' records and progress (`beNDMWGameRam`), the random numbers, the sound handles, the interned strings, the drawing context, and what the game loads once for good (`BecText.igb`, `_common/sbiallse.igb`).

## The main kinds of objects

| Object | Made by | Kept by | Only refers to it | Freed |
| --- | --- | --- | --- | --- |
| Player | file (ram); `GENERATE` (work) | its info; `beModelCtrlInfoRamData::_work` | enemies, bullets, camera, weapon, panels: by number | work at `REMOVE`, ram with the stage. Values and items are not in it but in `beNDMWGameRam` |
| Enemy | file; `beGenerater::spawnEnemies` picks a free ram and sends `GENERATE` | as the player; the generator counts the ram in `_enemyRamList` | bullets, hits: by name and number | work after the sequence `SQ_ERAS`. The generator strikes it off its list in `dropItemsForDead`, once `_isRun` is false |
| Bullet, effect | file; `generateFromParent` through a sub-command or a script | as the player | who made it knows its number at most (`beModelCtrlSCEffect::_geneRamNo`) | after its own `SQ_ERAS`. An effect that belongs to a sequence (`_isSeqDead`) is sent there when that sequence stops |
| Weapon in the hand | file; attached by `beWeapon`, `GENERATE` | its info; while carried also the player's appearances and `beWeapon::_attachDataList` | | taken off by `REMOVE`, which every `GENERATE` sends first |
| Menu window | `beNDMWStatus::updateRam`; children by their window | `_windowPro`; a child by its mother's `_subWindow` | | a child when it has closed, the first window when all is closed |
| Message | the sender | the messenger's one argument object; a delayed one has its own | | the arguments are emptied at the next selection, a delayed one after it was sent |
| Script | file | `beLua::_infoList`, the Lua state | other parts, by name | with the stage |
| Scene | a script (`DM…`) | `beDemoManager::_activeDataList` | | when its last entry is done |
| Stage file | `igResource::load` | `igResource::_directoryList`, with a count of the loads | its infos point back at it | as soon as its infos have been handed out (`beSystem::update`, `beFileListInfoManager`) |
| Card data | `beNDMWMcUtilCtrl` (buffer), `beNDMWLoadSlotPlayer` (what was read) | the load or save screen's `beNDMWLoadCtrl2CommonIntf` | the players' screens, the running request | the slot when no player uses it any more, the rest with the stage. In the logo stage when the check is done |
| Sound | `beCri` | `beCri`: handles for music, ambience and effects, made once | the caller has a number (`_playID`), no pointer | a handle never. A bank's buffer once it is in the sound memory |
| Texture | file | the `igTextureAttr` holds its `igImage`; the drawing context holds the record | the attribute knows the record by number (`_texId`) | with the last holder of the attribute, which deletes the record (`igTextureAttr::reset`) |

A model that ends goes this way: its sequence becomes `SQ_ERAS`; at the beginning of its **next** `updateRam` it sends itself `REMOVE`; that stops the sub-commands, sets `_work` to 0, takes the bound and the timers away and clears `_isRun`. The work is freed in that moment ([beModelCtrl.cpp](../../src/game/beModelCtrl.cpp)).

## Bare pointers that cannot dangle

| Members | Why |
| --- | --- |
| `_system`, `_messenger`, `_padManager`, `_lua`, `_luaManager`, `_targetObj`, `_sndMng`, `_gameRam`, `_viewerMang`, `_viewerPara`, `_viewerSIManager`, `_sceneInfoManager`, `beNDMWPanelObject::_manager`, `_insight`, `_insightCore`, wherever they occur | the target is a manager, the core or the viewer's parameters: there from the start of the program to its end |
| `igMetaField::_parentMetaObject`, `igObjectRefMetaField::_metaObject`, `igMemoryRefMetaField::_memType`, `igMemoryDirEntry::_memType`, `igMetaObject::_parent` | class descriptions, there for good |
| `_context` of the drawing extensions, `igPsx2VisualContext::_scissoringExt` | context and extensions live together, for good |
| `igViewerAction::_ref`, `igViewerSceneInfoManagerController::_application` and `::_viewerRenderer`, `igMousePosObserver::_guiSystem`, `igRadioGroupSelectedObserver::_group`, `igFieldChangeView::_synchronizer`, `igDirectory::_managingResource` | parts of the viewer and the loader, made once |
| `beModelCtrlInfoHitBody::_orgAABoxList` | the list belongs to the info, which outlives the work with the pointer |
| in the load and save screens `_comMdlCtrl`, `_commonIntf`, `_textOrder`, `_mesWin`, `_statDisp` (`beNDMWLoadIntf2…` classes) | all are in the same ram's `_dataList`, set at `GENERATE`, and nothing is taken out of that list during the stage |
| `beMatCtrlSearch::_parent` | never set: no code writes it |
| `beMemory`, the `igGuiComponent…` classes, `igOnOffValueObserver::_group`, `igInterfaced`, `igStatisticsItem::_manager`, `igCollisionCell::_grid`, `igAnimationTransitionDefinition::_baseAnimation` | the code is there, but the game was never seen to have such an object ([how it was looked at](#how-this-was-checked)) |

## Bare pointers whose target can go

"Cleared" says whether somebody sets the pointer to 0 when the target ends.

| Pointer | Owner of the target | Target ends | Cleared | What keeps it safe |
| --- | --- | --- | --- | --- |
| `beNDMWLoadSavePlWork::_haveSaveData` → `beNDMWLoadSlotPlayer` | `beNDMWLoadCtrl2CommonIntf::_slotSaveData` | `removeAccessPlayer`, when no player uses the slot any more | **no** | the order of the screens only, see [below](#dangerous-places) |
| `beNDMWLoadCtrl2CommonIntf::_inforam` → ram | its info | end of the stage | no | nobody reads it during the change |
| `beBaseInfoRam::_parentInfo` | file, manager, core | end of the stage | yes, `removeAllInfos` | a ram that somebody still counts then has 0 and not an old address |
| `beBaseInfoRam::_parentManager` | the core | end of the program | yes, the same place | |
| `igInfo::_directory` → file | `igResource::_directoryList` | after the infos were handed out | yes, `igDirectory::releaseDefaults` | |
| `beSvDeliver::_gameData`, `beSvReadMediaApi::_gameData`, `::_lodeData` → buffer | `beNDMWMcUtilCtrl::_svData` | with the card utility | no | read only while a request runs; the logo waits for the utility's end before it lets go of it, and at a stage change `beSaveUtil` goes before the screens |
| `igNode::_parentList` → groups above | the groups above them, or the scene | when that group is released | yes, `igGroup::userRelease` and `removeChild` | |
| `igView::_model`, `igModel::_views` | whoever made them | | yes, both ways: `igModel::userRelease`, `igView::setModel` | |
| `igTextureUnloadAttr::_texture` | the shadow shader, which holds both | with the shader | no | both go together |
| `igAttrStack::_lastIncrementalFlushedAttr`, `_cachedRenderPackage`; `igSorter::_cachedPackage`, `igRenderPackage::_cachedStateAttrs`; the uncounted lists `_stateAttrs`, `_geomAttrs`, `_tmpAttrs`, `_flushedAttrs`, `_lightAttrAddrs`, `_updateLightAttrs`, `igDisplayListAttr::_contents` | the scene | any time a model or an attribute goes | yes, but late: `igCommonTraversal::reset` | the list of one frame is built, drawn and emptied before the next one is built; `clearScene` empties it once more |
| `igFrustCullTraversal::_curMVMat`, `_curProjectionMat` | the traversal's matrices | each frame | yes, `reset` | |
| `igVisualContext::_blendMatrices` → matrices | an `igBlendMatricesAttr` | with that attribute | **no** | read only when vertices are blended, and each blended piece sets it anew |
| `igBlendListRecord::_fwdPtr` → place in a list | `igCompiledGraph::_compiledList` | when that list grows | no | it is taken when the list is complete |

The pointers in the structures around a hit test (`igHit`), in the drawing context's own records and in the sound and film libraries are not in the table. They belong to one call or to one library.

### Global variables

`beModelCtrl::callLua` sets these before it runs a model's script, and **leaves them as they are afterwards**:

| Variable | Points at | Owner |
| --- | --- | --- |
| `g_mdlEntity` | the model's ram | its info |
| `g_mdlMatrix` | the matrix in the model's node | the ram |
| `g_mdlInfoName`, `g_hitterInfoName`, `g_mdlCallName` | names | the infos and commands |
| `g_mdlWorldPosTarget` | a variable on the stack of `runAiMap` | set to 0 when the script is done |

- While the stage runs, the first ones stay valid, because no ram goes away. They may only name the wrong model.
- After a stage change they point at freed memory until the next model calls a script.
- `g_mdlEntity` is set to 0 before the scripts of scenes, generators, areas, the logo and the load screens. It is not before `boot.lua`, `start.lua`, `first.lua`, timers and windows.
- What keeps it safe is the scripts. The two functions that follow `g_mdlEntity`, `MDLisSeqName` and `BLPgetDamageRank`, are used by 86 scripts of the USA version, and by their names (`hit…`, one `aim…`) all of them are run by a model.

`g_beSystem`, `g_beMessenger`, `g_matCtrl`, `g_beDemoManager`, `g_be`, `g_targetObj` and `g_targetMessenger` are managers.

## Dangerous places

These are the places where a new version can go wrong although the original does not, because it does something in another order or frees something sooner.

1. **The card slot of a player.** `_haveSaveData` is set when a card was read and never cleared; in the original's memory it can be seen pointing at a freed slot. `removeAccessPlayer` ([beNDMWLoadCtrl2.cpp](../../src/game/beNDMWLoadCtrl2.cpp)) frees the slot when the last player leaves it. That happens at four places: back at the choice of a slot, both when loading and when saving; after a save was taken; and when leaving after a save was written. Everything that reads the pointer (the four save areas, the status window of an area) has been closed before, or reads the player's record instead. When a save is taken, a counted pointer (`savedData`) holds the one record over the release. If you close a window later than the original does, it reads a freed slot.
2. **A script that removes its own model.** `updateRam`, `callLua`, `CHKBULLET` and the sub-commands keep the work in a plain variable while a script runs, and `callLua` and `CHKBULLET` read it afterwards. A `REMOVE` from that script to its own model would free it under them. No script does that. In the scripts `REMOVE` goes to the menu (`SUBWND`, 130 times), to layers (`LAYERCTL`, 98) and to players (`PLAYER`, 14). Those 14 are all scripts of an area (`mat…`), which `beMatCtrl` runs outside a model's update. A model ends by itself with `SQ_ERAS`, one update later.
3. **Too many selections during a send.** `beMessenger::dispatchSelected` keeps the selection it is working on in a plain pointer. The 64 places are used in turn, so an answer that selects 64 others gives that place away. It is in [the original's own bugs](../systems/original-bugs.md).
4. **A window and its children count each other.** `beNDMWWindow::_mother` is a counted pointer, and the mother counts the child in `_subWindow`. The ring is only broken when the child has closed and `updateTree` takes it off the list. Whoever drops `_windowPro` while a child is open leaves the whole tree in memory. The menu waits for all children, and the soft reset waits until the menu has closed.
5. **An enemy's ram used again.** The generator takes an enemy for dead when `_isRun` is false. If the ram is given to another enemy before the generator has looked, the first one is counted as alive for as long as the second is. This was read in the source, not seen in the game.
6. **Scenes that end their stage.** `beDemoManager::removeAllInfos` during its own update would free the list it walks. Hence the note in `_calledRemoveAll`.
7. **Strings of the messenger.** The name of the next stage is a text in a buffer that lives for one call. `beSystem::_nextStage` is an [interned string](lists-and-strings.md#interned-strings) and keeps its own copy.

## How this was checked

The list of bare members comes from two sides: the 136 uncounted object members in the engine's own class descriptions, and the plain pointers in the headers under `include/dw4`. The order of the managers, and what the pointers hold, were read from the memory of the USA version for the PS2, in about 500 savestates: most stages, fights with one to four players, shops, and some of the title, load and save screens. A savestate is one moment, so it can show that a pointer dangles, but not that it never does.

- **The card slot really dangles.** In 13 of the 23 savestates with a load or save screen, `_haveSaveData` of at least one player points at a freed slot. In some of them another object already lies there, a list of floats or a number.
- **No other bare member of a living object was found to point at something freed.**
- Every info of a running stage has `_directory` = 0, and every ram points at a living info and manager (looked at in a part of the savestates).
- No window without an owner: a menu was open in 20 savestates, and every window belonged to its tree. In all others there was no window at all.
- In 12 savestates picked at random, all 218 running models had a work, and none of the 5,565 others.

Not known:

- Whether the menu is ever dropped with a window still open, when a stage change comes from somewhere else than the menu or the soft reset.
- The members of the classes the game was never seen to use were only read, not followed further.
- Plain pointers to blocks of memory were not all looked at; what a class allocates itself is freed by its field descriptions or its `userRelease`.
- The other versions were not measured. The source of these parts is the same.
