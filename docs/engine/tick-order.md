# What happens in which order in one tick

One tick is one turn of the main loop: the clock is read, everything moves once, one picture is drawn, and the program waits for the screen. This page is the order of it, for somebody who writes the game anew or wants to know why something shows
one picture late. The loop itself is in [engine-boot](engine-boot.md#the-loop), what a manager and its infos are in [architecture](architecture.md#everything-is-a-managed-object).

```mermaid
flowchart TD
    subgraph tick["igStandaloneViewer::run, once a tick"]
        direction TB
        clock["Clock: igInsightCore::handleEvents<br/>one time for the whole tick"]
        pads["Controllers are read: igPsx2Controller::readPad"]
        view["The view is worked out: igViewerSceneInfoManager::update<br/>from where the camera was put in the last tick"]
        system["Length of the frame, next stage's file: beSystem::update"]
        delayed["Delayed messages that are due: beMessenger::update"]
        sound["Sound driver, fades: beCri::update"]
        load["One step of loading, first.lua: beFileListInfoManager::update"]
        padman["Buttons and sticks for the game: bePadManager::update"]
        demo["Scenes: beDemoManager::update"]
        target["Known positions are forgotten: beTargetObj::update"]
        camera["Camera: beCameraCtrl::updateRam<br/>most dungeons: only after the areas and panels"]
        anim["Particles, then the models' actions: beAction2::updateRam"]
        models1["Models: effects, bullets, enemies, items, objects<br/>beModelCtrl::updateRam"]
        areas["Areas of the ground and their scripts: beMatCtrl::updateRam"]
        panels["Numbers, meters, technique panels, menus, shadow"]
        gen["Soft reset, then new enemies: beGenerater::updateRam"]
        players["Players: beModelCtrl::updateRam"]
        walk["Walk through the scene: igViewerRenderer::traverse<br/>bones, recorded matrices, fades"]
        send["Send the picture: igViewerRenderer::draw<br/>particles are worked out here"]
        wait["Wait while more than two pictures ahead: p2SwapBuffers"]
        clock --> pads --> view --> system --> delayed --> sound --> load --> padman --> demo --> target --> camera --> anim --> models1 --> areas --> panels --> gen --> players --> walk --> send --> wait
    end
    wait -->|same stage| clock
    wait -->|"stage change asked for"| clear["igStandaloneViewer::clearScene"] --> clock
```

There is no network code. Movement, walls, floors, hits and damage are not steps of their own: each model does all of them in its own turn, before the next model begins.

## The order in full

`igInsightCore::handleEvents` ([igInsightCore.inc](../../src/engine/insight/igInsightCore.inc)) reads the clock and the controllers and calls the managers one after the other (`igSerialScheduler::update`). It works from a copy of the list, so a manager that comes or
goes changes the next tick only. `igInsightCore::drawFrame` follows.

The first ten managers are always there, in this order:

| | Manager | Does in its turn |
| ---: | --- | --- |
| 1 | `igViewerSceneInfoManager` | sets the time of the picture, moves along the camera path and makes the view matrix (`beCameraMode::transform`) |
| 2 | `igActorManager` | nothing |
| 3 | `beSystem` | keeps the length of the frame; begins to load the file of the next stage or takes it when it is there |
| 4 | `beMessenger` | sends the [delayed messages](messenger.md#delayed-messages) whose time has come |
| 5 | `beCri` | gives the sound driver its turn, moves fades on, stops voices that are over |
| 6 | `beFileListInfoManager` | one step of [loading a stage](stage-loading.md#loading-it) |
| 7 | `bePadManager` | copies the controllers' state and finds what was newly pressed |
| 8 | `beLua` | nothing. Scripts run where they are called |
| 9 | `beDemoManager` | plays the [scenes](demo-manager.md) until each has to wait |
| 10 | `beTargetObj` | forgets the [positions](target-object.md) of the last tick |

The others are put in the list when the first info of their kind is offered (`beBaseInfoManager::appendInfo`), so **their order comes from the stage's files and not from the code**. It is nearly the same in all stages. This is that of
`stag0101`:

| | Manager | Does in its turn |
| ---: | --- | --- |
| 12 | `beSound` | drops old notes about what was played |
| 14 | `beCameraCtrl` | moves the eye and what it looks at after the players' middle; shakes; blends. In most dungeons much later, see below |
| 16 | `beChangePosTransform` | puts one node at the players' middle |
| 18 | `beTextureCtrl` | changes pictures for the language, only once a stage |
| | `beWaterPlain` | the waves; in stages with water, before the particles |
| 20 | `beParticleCtrl2` | starts and stops particle effects |
| 22 | `beAction2` | [actions](model-actions.md): starts the parts of an action, ends them, fades and flashes, for all models |
| 23, 24 | `beNDMWMdlEffect`, `beNDMWMdlPBullet` | effects, bullets of the players |
| | `beNDMWMdlEBullet` | bullets of the enemies; in stages that have them, between those two (in `stag0103` behind them) |
| 26 to 29 | `beNDMWMdlEnemy`, `beNDMWMdlItem`, `beNDMWMdlPlayer2`, `beNDMWMdlObject` | enemies, items on the ground, the kind `PLAYER2`, and everything else that is a model |
| 30 | `beMatCtrl` | which player stands on which [area](material-contact.md); an area's script runs when that changes |
| 31, 32 | `beNumberCtrl`, `beMeterCtrl` | numbers and bars creep towards their value |
| | `beNDMWMdlMapBase`, `beNDMWMdlMapCursor` | the map of a dungeon; between numbers and bars |
| 33 | `beNDMWPanelWaza` | the panels for techniques and items |
| 34, 35 | `beSelectCtrl`, `beNDMWStatus` | choice boxes; the status window, the shops and all they contain |
| 36 | `beShadow01` | puts the shadows' light over the players' middle |
| 39 | `beNDMWStageCtl` | the soft reset |
| 40 | `beBkColor` | the colour behind everything, once a stage |
| 41 | `beGenerater` | makes [new enemies](../systems/enemy-spawn-system.md), drops the items of dead ones |
| 42 | `beNDMWMdlPlayer` | the players |

Eleven more are in the list and do nothing by themselves; they only answer messages: `beStaticInfoCtl` (11), `beSeCtl` (13), `beHitLandModel` (15), `bePoint01` (17), `beSwitchCtrl` (19), `beActionStarter` (21), `beHitLandDeliv` (25),
`beLayerCtl` (37), `beLightCtrl` (38),
`beWeapon` (43) and `beFont` (44). `beNDMWGameRam`, `beDBManager` and `beTimer` are never in it, or take themselves out in their first turn.

**How this was checked.** The order was worked out from the infos in the files of all 98 stages and read from the original's memory in each of them; the two agree wherever both exist: `stag0000` and `stagIS07` have no list of infos to work from, so theirs was read from memory only. What differs from the table:

| Stages | Difference |
| --- | --- |
| 54 of the 57 dungeon floors (`dng...`; not `dngq5b1e`, `dngq5b1h`, `dngq5b1v`) | the camera comes from a file of its own that `boot.lua` asks for. It moves **after** the enemies and `beBkColor`, before `beGenerater` and the players |
| `stag0205` | enemies after items, `PLAYER2` and objects |
| boss stages `stagBS01` to `stagBS06`, except `stagBS02` | objects before items; in `stagBS03` even before the players' bullets and the enemies |
| lobby and shops, `stagML...` | no enemies, items or bullets |
| title, loading and saving, `stagIS...` | the screens' own managers (`beNDMWTitle2`, `beNDMWLoadCtrl2`, `beNDMWLoadIntf2`, `beNDMWSaveCtrl`, `beNDMWSaveIntf`) at the end, `beSaveUtil` behind them |

`beCameraCtrl` also takes itself out and puts itself at the end in the very first turn it ever has after the program starts. That holds for one stage only.

### Several of the same kind

`beBaseInfoManager::update` goes through its infos in the order of the files, and through the running copies of each by number.

- **Players.** `boot.lua` asks for the models in the order of the player numbers, each file once. So the order is that of the models' first owners: with player 1 and 3 as the same Digimon and player 2 as another, the turns are 1, 3, 2.
- **Enemies.** By kind in the order of the stage's file, and within a kind by the number of the copy, which is the first free one when it is made. It says nothing about their place or age.
- **Receivers of a message** to a group answer in the order they were registered, which is the same one.

## One model's turn

`beModelCtrl::updateRam` ([beModelCtrl.cpp](../../src/game/beModelCtrl.cpp)) does all of this for one model:

1. **Wish.** The buttons (`beNDMWMdlPlayer::updateControl`) or the [AI](model-controller.md#each-frame). A new sequence starts at once and its commands run until one waits.
2. **State.** Poison, sleep and the like, for players and enemies (`beNDMWMdlPEBase::onUpdateRam`).
3. **Turn and move** (`beModelCtrl::applyMoves`), or follow what it is locked to. Then the moving floor it stands on.
4. **Goes on** with the sequence if what it waited for is over; the commands behind run at once.
5. **Hits, effects, sounds** (`beModelCtrlSubCom::update`). A hit box asks its group with `CHKBULLET`.
6. **Walls, then the floor** (`beModelCtrl::checkWallAndFloor`): the place is put right and a fall begins or ends.

So a hit box is tested where the model has moved to, but **before** the wall pushes it back.

A hit is over within the attacker's turn. The model that is hit runs its script `hit`, which works out the [damage](../systems/combat-damage.md), takes the points and starts the sequence for being hurt, and only then the attacker goes on. The
boxes of the model that is hit are worked out once a tick, at the first test, and used for all others of that tick (`beModelCtrlInfoHitBody::getAABoxList`).

## Messages and scripts

A message is a function call: the receiver does its work and answers before the sender goes on. The same holds for a script, whoever calls it. What the receiver **starts** by it, a movement or an action, goes on in the receiver's own turn:

| Sent | The receiver moves |
| --- | --- |
| to a model whose turn is still to come | in this tick |
| to a model that had its turn | in the next tick |
| with a delay | the message goes out at the start of a later tick, before all models |
| by a scene (`be:DM...`) | the message goes out in the turn of `beDemoManager`, before all models. A demo handed over later in a tick begins in the next |

A delayed message queued by another delayed one can still go out in the same tick.

## Who sees what, and how late

| | |
| --- | --- |
| camera | In tick 10 the controller takes the places the players had at the end of tick 9 and moves the camera; the view matrix is made from that at the start of tick 11. **The picture shows the players of tick 11 with a camera that follows those of tick 9.** Neither the late place in the dungeons nor the number of players changes this, as the players come last in both |
| a camera path in a scene | not late: the path is read at the time of the tick |
| walking direction | the stick is turned by the view matrix of this tick, the one the picture is drawn with |
| enemies | aim at where the players were at the end of the last tick. The places are asked for once a tick, by the first who needs them, and kept (`beTargetObj::gatherPositions`) |
| homing bullets of players | the enemies' places are also kept from the first question on. Bullets have their turn before the enemies, so these are the last tick's |
| areas of the ground | the players' places at the end of the last tick: an area's script runs one tick after the step |
| shadows' light | the same |
| players | move last and test their hits against enemies that have moved already |
| an enemy hit by a player | loses its points at once and is hurt from its next turn on, one tick later |
| a player hit by an enemy | is hurt in this tick, since the player's turn is still to come. The bar follows in this tick too, but one hurt in its own turn, as by poison, shows it in the next |
| bullets and effects | are made in the turn of the one that fires, after their own kind had its turn. They stand at their first place in this picture and move from the next tick on |
| a new enemy | is made after all enemies had their turn; it is in the picture and acts from the next tick on |
| an action's bones | are worked out when the picture is drawn. Who asks for a bone (`GETBONEMATRIX`) or a recorded path (`igTransformRecorder`) gets the last picture's |
| panels | a panel reads the buttons before its player does. What is chosen there the player begins in the same tick; a panel the player opens listens from the next |
| an action's end | a model that waits for its action sees the end in the same tick, since `beAction2` comes first |

## Not every tick, and not by time

Nothing is done "every second tick" by a counter. What is rarer hangs on a timer in nanoseconds: poison every 2 seconds (`beNDMWMdlPEBase::onUpdateRam`), an enemy's next choice (`AITIMER`), `METAL`, the steps of a shake, the generators.

Most movement goes by the time that has passed. These are the exceptions a program with another picture rate has to know, since they **count ticks**:

| | |
| --- | --- |
| buttons held down | repeat after 10 ticks and then every 6 (`bePadData::updateButtons`) |
| turn attack | the eight timers for the stick's directions count down one a tick (`beNDMWMdlPlayer::updateControl`) |
| numbers and bars | a fixed step a tick (`beNumberCtrl::updateRam`, `beMeterCtrl::updateRam`) |
| a refused choice | 16 ticks before the box listens again (`beSelectCtrl::updateRam`) |
| loading | each step at least one tick, two empty ones before the infos are offered |

And these take only so much time from a long tick:

| | At most |
| --- | --- |
| a model's movement, blending of the camera (`beBaseInfoRam::getTimerFrameDelta`) | 3 frames, 50 ms |
| a camera path (`beCameraMode::transform`) | 50 ms |
| the loading card | [33.3 ms](stage-loading.md#the-cards-clock) |
| hit boxes, late effects and sounds, timers, animations, particles, delayed messages | no limit |

So after a hitch a hit box can be over although the model has hardly moved.

## What differs

| While | |
| --- | --- |
| **a stage loads** | `_isActive` is 0 and `beBaseInfoManager::update` does nothing, so of the managers only the first ten work. The loading card is moved by the walk for the picture |
| **the stage begins** | tick A: `start.lua`. Tick B: `_isActive` becomes 1. Tick C: `beSystem` opens the gate, `first.lua` runs, and all managers have their first turn, in this order |
| **the stage changes** | `NEXTSTAGE` only notes the name. The tick goes on to its end with its picture; then `igStandaloneViewer::clearScene` takes away every info |
| **a window is open** (status, shop) | the clock runs on. At the opening `beNDMWStatus::onMessage` sends `ONFREEZE` to all models, the generators and the sound and stops the queue of delayed messages. A frozen model leaves its turn at once. The particles' clocks stop too. The camera, areas, numbers, scenes and the window go on. For all players it is the same window and the same halt |
| **START is pressed** | the freeze falls into that player's turn, at the end of the tick: enemies have moved already, players whose turn is later have not |
| **a scene plays** | nothing stands still by itself. The script takes the control away (`OFCTRL`) and chooses another camera (`SETDEMOCAMERA`); the box camera stops as long as that runs |
| **a movie plays** | the film is decoded and shown in the drawing half (`igMovieRenderer::draw`). The buttons that end it are asked for in the turn of `beMovie` |
| **several players** | the camera and the shadows' light follow the middle of all. From three players on, simpler models are loaded (`q_...` in place of `p_...`). There is one view for all |
| **the soft reset** | asks for the stage change five ticks after the buttons, later if a window has to close first (`beNDMWStageCtl::updateRam`) |

## What is done while drawing

The walk through the scene (`igViewerRenderer::traverse`) does more than look. Once a picture is drawn from several sides, or not at all, this has to move somewhere else. The walk skips what is out of sight, with everything below it, so there
**these things stand still**:

| Node | Does in the walk | Out of sight or walked twice |
| --- | --- | --- |
| `igActor` | works out the bones for the time of the picture | keeps the old ones, and `GETBONEMATRIX` gives those |
| `igTransformRecorder` | notes its place in the world and in the view, for models that hang on a path | keeps the old place; a second walk overwrites the place in the view |
| `beLOA` | fades what comes near the camera (`beLOA::traverse`): the state changes with the distance and the time since the last walk | stops half faded, then catches up in one step. Two views pull at one state |
| `ParticleTimer` | sets the start of an effect to the time of its first walk (`ParticleTimer::traverse`) | an effect goes on unseen until its time is over, since `beParticleCtrl2` counts the end from that start by the clock. If it is made out of sight, the start is still that of its last use, so as a rule it is over in its next turn and never shows |
| `ParticleArray` | not in the walk but when the picture is sent (`igParticleAttr::apply`): works out the points and writes them into one of two arrays in turn (`ParticleArray::update`) | nothing is worked out; sent twice, it takes the other array, which the last picture may still be using |
| `beModelCtrlNode2`, `beNodeAnim` | the time of the model, of the loading card | |
| `beCopyModelCtrl2`, `beCopyTransform` | take the matrix, and the first also the time, from another node | one tick old if the copy is visited before its source |
| `beResetNode` | turns its children to the camera | right for each view |
| `igProjectiveShadowShader` | draws the shadows into a texture first | |

Outside the walk one manager asks whether something can be seen: `beWaterPlain::updateRam` moves the waves only while the water is in the picture.

## What waits for the hardware

| Waits for | Where | Until then |
| --- | --- | --- |
| **the screen** | `p2SwapBuffers` at the end of the tick, when more than two pictures are ready but not shown | the main thread sleeps; the threads that load have the processor. This is the only thing that keeps the game's speed, about 59.94 ticks a second |
| the drawing chips | `p2WaitDmaSequence`, before data is changed that is still being fetched | the main thread sleeps |
| **files of a stage** | a thread of the lowest priority reads them (`igResource::enableAsynchronousLoading`); each tick one question, `igResource::isLoadFinished` | ticks and pictures go on with the loading card. One file after the other |
| files named inside another file | `igResource::loadSynchronous` | the loading thread waits, not the game |
| end of loading | `igResource::disableAsynchronousLoading` waits for the thread to end | the tick stands still, but the queue is empty by then |
| **sound banks** | `ISDONETRANS` once a tick (`beCri::isTransferDone`), only while loading | the step of loading is held |
| music | `beCri::playStream` starts it and does not wait. While the old piece still sounds, it is faded out, and `beSound` sends itself the same `PLAY` again as a delayed message | the game goes on. While a window is open the delayed messages stand still, and so does this |
| **memory card**, reading and writing | each request is given and asked for once a tick (`beSvConnectCheck::poll`) | the screen goes on. Only in the stages with `beSaveUtil` |
| memory card, is one there | `beSvConnectCheck::probeSlot` | **the tick stands still**, for each slot, whenever the search begins anew |
| the first use of the card | `beSvStartApi::update` loads two modules | the tick stands still, once |
| the start of the sound | `igAdx::setInsideFiles` reads the lists of the archives in a loop of short sleeps | the tick stands still, once |
| controllers | nothing: the last state that came is taken. A controller that is being set up gives none for some ticks | |

Two switches for bad times are there and nothing sets them: `beSystem::_isFrameSkip`, which would leave out the managers and the buttons for a tick, and `beSystem::_execDvdErr`, which would hold loading and sound while the disc cannot be read.
No function of the program writes either.

There is no step that makes up for lost ticks. A long tick is one tick with more time in it.

## Open questions

- What the player sees when the disc is taken out while a stage loads. The field for it is never set, and it has not been tried.
- Whether the first stage after the start really has the camera at the end: it follows from `beCameraCtrl::updateRam`, but every state that was read is of a later one.
- How long `beSvConnectCheck::probeSlot` holds a tick on a real console.
