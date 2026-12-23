# The parts of the program, and what each needs

For whoever writes the game anew, in another language or for another machine: which parts there are, which can be written first, which only go together, and where the cuts between them are thin. The layers and the managers are in [the engine as a whole](architecture.md), the addresses in the [module map](module-map.md).

**How to read the numbers.** "Gfx 192" in the row of a part means: its code calls 192 different functions of Gfx, virtual ones and those written in a header included. They were counted in the source with clang; for sixteen pairs the compiled files were counted too and agree, but for functions a compiler puts in place. Left out are the descriptions of the classes (`arkRegister` and what belongs to it), which a generator wrote and which name nearly everything. The size is that of the original's code, in thousands of bytes; the functions are those in `src/` without the generated ones.

```mermaid
flowchart TD
  Scripts["Lua scripts"] --> Game
  Game["The game: managers, models, values, menus"] --> Viewer
  Game --> Saves["Saves"]
  Game --> Sound["Sound and movies"]
  Viewer["Viewer and Insight: the frame"] --> Scene
  Game --> Scene["Scene graph and attributes"]
  Scene --> Gfx["Gfx: igVisualContext, 75 functions"]
  Scene --> Enbaya["Enbaya: skeleton animation"]
  Gfx --> P2["p2, 137 functions, and the VU1 programs"]
  Gfx --> Png["libpng, zlib"]
  Sound --> CRI["CRI, 67 functions"]
  Scene --> Core
  Viewer --> Input["WindowInput"]
  Core["Core: objects, memory, files, threads"] --> Sony
  Input --> Sony["Sony, 103 functions"]
  Saves --> Sony
  P2 --> Sony
  Core -. "the clock, 3" .-> P2
  CRI --> Sony
```

## The engine

Every part needs Core, and nearly all need the maths; that is not repeated. The folders are in `src/engine/`.

| Part | Folder | Size | Functions | For | Needs | Used by |
| --- | --- | ---: | ---: | --- | --- | --- |
| Core | `core/` | 508 | 1,912 | [objects that describe themselves](objects-and-metadata.md), [lists and strings](lists-and-strings.md), [memory](memory-pools.md), files, threads, [reading `.igb`](igbinary-format.md) | Sony 52, C library 33, p2 3 (the clock) | all |
| Maths | `maths/` | 56 | 209 | vectors, [matrices](matrix-primitives.md), boxes, spheres, rays | Core 24 | nearly all |
| DataPump | `datapump/` | 14 | 34 | [random numbers](../systems/rng.md), matrix stacks, settings, and "pumps", which write a changing value into an object's field | | SceneGraph 20, Gfx 9, a few others |
| Gfx | `gfx/` | 251 | 781 | the drawing interface `igVisualContext`, pictures, vertices, and their PS2 classes | p2 134, libpng 25, DataPump 9 | Attrs, SceneGraph and what draws |
| p2 | `*.cpp` | 160 | 421 | [the PS2 renderer](p2-renderer.md) | Sony 31, Core 3 (memory) | Gfx 134, Core 3 |
| VU1 programs | `gfx/vu1/` | 109 | | [transforming, lighting, clipping](vu1-programs.md) on the vector unit | | p2 |
| Attrs | `attrs/` | 78 | 321 | the states of drawing as objects: texture, colour, blending, light, mesh | Gfx 192 | SceneGraph 144, the viewer 24, movies 20, the game |
| SceneGraph | `scenegraph/`, `scenesearch/` | 328 | 603 | [nodes, the ways through them](drawing.md), animations, figures with bones | Attrs 144, Gfx 44, DataPump 20, Enbaya 8 | the game, the viewer |
| Enbaya | `enbaya/` | 8 | 50 | [unpacking skeleton animations](../systems/enbaya.md) | C library 4 | SceneGraph 8 |
| WindowInput | `windowinput/` | 14 | 68 | window, controllers, keyboard, mouse | Sony 16, Gfx 5 | the game's pads, Gui, Insight |
| Audio | `audio/` | 12 | 47 | Alchemy's own sound sources on the I/O processor | Sony 5 | movies 3 |
| Gui | `gui/` | 52 | 135 | fonts, event dispatcher, hot keys, `igRenderer`, and the viewer's windows | SceneGraph 20, Gfx 8, WindowInput 6, Attrs 5 | the viewer 21, the game a few |
| Insight | `insight/` | 32 | 83 | [the frame loop](engine-boot.md#the-loop): the list of managers, renderers and what runs each frame | Gfx 15, Gui 5, WindowInput 5 | the viewer 32, every manager |
| Viewer | `viewer/` | 61 | 178 | [the scene of a stage, its cameras and its clock](viewer-scene-info-manager.md) | SceneGraph 57, Insight 32, Attrs 24, Gui 21 | `main` 9, the camera 3, the pads 1 |
| Lua binding | `lua/` | 43 | 101 | functions and objects of C++ for scripts | Lua 61 | the game's scripts 7 |
| Base | `base/` | 36 | 90 | Alchemy's frame for tools that change a scene | SceneGraph 5 | Collision 5 |
| Collision | `collision/` | 12 | 17 | a grid of cells over a scene, with the groups of meshes in each | Base 5, SceneGraph 5, Gfx 2 | nobody |

**No part of the game calls Collision, and so none needs Base.** `main` registers their classes and that is all; the game has [its own hit check](hit-land.md). Whether a file on the disc holds an object of these classes is not known.

## The game

All in `src/game/`, except the last row. Most files are one manager each. Every part here needs the first row, "managers"; that is not repeated either.

| Part | Files | Size | Functions | For | Needs |
| --- | --- | ---: | ---: | --- | --- |
| managers | `beBaseInfoManager`, `beMessenger`, `beSystem`, `beTimer`, `beDBManager`, `beMemory`, `beStaticInfoCtl` | 22 | 134 | the base of all managers, their infos and rams; [messages](messenger.md); the databases | Insight 4 |
| start | `GameMain`, `lib*RuntimePlugin` | 18 | 30 | `main`; creates every manager | the viewer 9, one or a few of each part |
| stages | `beFileListInfoManager`, `beNDMWStageCtl`, `beNDMWAfsSetup` | 13 | 23 | [loading a stage](stage-loading.md) | pads 4, SceneGraph 4, sound 3, scripts 2 |
| scripts | `be`, `beLua`, `beLuaState` | 27 | 162 | [the 116 functions](script-functions.md) for the scripts, and running them | models 14, `igAdx` 8, Lua binding 7, SceneGraph 6 |
| models | `beModelCtrl*`, `beAction*`, `beHitLand*`, `beGenerater`, `beMatCtrl`, `beLayerCtl`, `beDemoManager`, `beTargetObj`, `beWeapon`, `beSwitchCtrl`, `bePoint01`, `beChangePosTransform` | 93 | 231 | [sequences and actions](model-controller.md), hits, [spawning](../systems/enemy-spawn-system.md), layers, scenes | SceneGraph 52, Attrs 10, scripts 2 and their globals |
| actors | `beNDMWMdl*` without the map | 42 | 55 | players, enemies, bullets, items lying about | values 18, models 15; ten classes come from the models' |
| values | `beNDMWGameRam`, `beNDMWItemBase`, `beNDMWShinkaCtrl` | 75 | 87 | [the players' values](game-ram.md), items, damage, growth, digivolution | text 3, actors 2, scripts 2, menus 2; random numbers |
| picture | `beCamera*`, `beLightCtrl`, `beParticleCtrl2`, `ParticleArray`, `beShadow01`, `beWaterPlain`, `beTextureCtrl`, `beBkColor`, `beSeCtl` | 24 | 74 | camera, light, particles, shadow, water | Gfx 29, SceneGraph 27, Attrs 8, the viewer 3 |
| text and cursors | `beFont`, `beSelectCtrl`, `beNumberCtrl`, `beMeterCtrl` | 21 | 53 | [texts](../systems/font.md), [cursors](selectctrl.md), digits, bars | SceneGraph 17, Gfx 8, Attrs 5 |
| pads | `bePadManager`, `bePadData`, `beKeyboardReceiver` | 4 | 26 | what each player presses | SceneGraph 9, Gui 5, WindowInput 4 |
| menus | the other `beNDMW*` | 397 | 506 | title, name, [windows](windows.md), [shops](shop-windows.md), [loading and saving](load-screens.md) | values 21, saves 5, text 3, models 3, pads 2 |
| saves | `beSaveApi`, `beSaveUtil` | 26 | 82 | [the memory card](save-card-api.md) | Sony 16 |
| sound and movies | `beSound`, `beCri`, `beMovie` | 29 | 72 | [the cues of a stage](sound-format.md), [playing a movie](movie-controller.md) | `igAdx` 20, SceneGraph 15, CRI 7, movies 5 |
| `igAdx`, movie classes | `src/audio/`, `src/movie/` | 41 | 131 | CRI's sound, files and movies as objects of the engine | CRI 39 and 35, Gfx 22, Attrs 20, SceneGraph 16, Sony 10 |

Another 331 thousand bytes are the descriptions of the game's classes and their lists (`game/bec/`, `game/ndmw/`). There is no part for a network: the program has no such code.

## The seam the calls do not show

Most of the game's parts hardly call each other. They send [messages](messenger.md) to a name, and that is where one can be taken out and replaced:

| Part | Its names |
| --- | --- |
| models | `MODELCTRL`, `GENERATER`, `HITLANDMODEL`, `HITLANDDELIVER`, `LAYERCTL`, `MATCTRL`, `SWITCHCTRL`, `ACTION`, `ACTION_BROADCAST`, `PLAYERPOINT`, `PLAYERARMS`, `HITPLAYERBULLET`, `HITPLAYERTALK`, `HITENEMYBULLET` |
| actors | `PLAYER`, `PLAYER2`, `ENEMY`, `DROPITEM` |
| values | `GAMERAM` |
| text and cursors | `TEXTCTL`, `SELECTCTRL`, `NUMBERCTRL`, `METERCTRL` |
| picture | `CAMERA`, `LIGHTCTRL`, `WATERPLAIN`; `beParticleCtrl2` answers to `MODELCTRL` too, `beSeCtl` to `ACTION_BROADCAST` |
| menus | `SUBWND`, `NDMWPANEL`, `TITLE2`, `LOGO`, `MAPBASE`, `LOADCTRL2`, `LOADINTF2`, `LOADINTF2_ALL`, `SAVECTRL`, `SAVEINTF`, `SAVEINTF_ALL` |
| managers | `DATABASE`, `STATICINFO` |
| others | `STAGECTL` (stages), `SAVEUTILITY` (saves), `SOUND`, `MOVIE` |

- The menus send the most: 115 places address the models, 55 the text and cursors, 34 the values, 15 the saves.
- Of the messages the scripts send at once (`sd`), four of five go to the models, and more than half to `MODELCTRL` alone.
- So a script needs the interpreter, the 116 functions and these names, and nothing else of the program.

## What stands on its own

- **Enbaya** needs four functions of the C library.
- **The maths** need Core only for lists and the description of their types.
- **Saves** need the managers and 16 functions of Sony's: 13 for the card, three for the multitap. Nothing in them knows a menu.
- **The managers** need Insight for four functions: finding a manager by its class, starting and stopping its update, handing on an info.
- **The values** call nothing that draws. With the managers and the messenger they can run and be tested without a picture: damage, growth, items, digivolution. What an enemy drops is not here but in `beGenerater`.

## What only goes together

- **SceneGraph, Attrs and Gfx.** A mesh, a texture or a light is an attribute, and an attribute is little more than calls to Gfx. But none calls back upwards.
- **Models, actors and scripts.** The models run scripts, and the scripts' functions work on the model that is running, through globals (`g_mdl...`). The actors are models with other functions.
- **Values and actors**, loosely: the values ask an enemy or a player two things about poison.
- **Viewer, Insight and Gui.** They are the frame loop and the interface of a development tool. The game calls 13 functions of the viewer: nine from `main`, the others from the camera and the pads.
- **Core and p2** know each other: Core takes its clock from p2, p2 its memory from Core. Three functions each way.

## Where to cut

| Between | Functions | What they are |
| --- | ---: | --- |
| everything and `igVisualContext` | 75 | the whole drawing interface; 57 of them are called by Attrs. The place for a new renderer |
| Gfx and p2 | 137 with Core's three | the same one step lower: textures, vertices, state and packets as the PS2 wants them |
| SceneGraph and Enbaya | 8 | create, length, keys at a time |
| the game and `igAdx` | 28 | open, play, stop, volume, and reading files from the archives |
| the game and the movie classes | 5 | start a movie, ask for its state |
| the game and the viewer | 13 | `main`'s nine: begin, events, draw a frame, end; the camera's and the pads' four |
| pads and WindowInput | 4 | a controller's number, whether it is there, its buttons and sticks |
| Gfx and libpng | 25 | one class, `igFileImagePng` |

## Published libraries

A new program takes these from its language or its system. The number is how many of their functions are called from outside the libraries.

| Library | Functions | Called by | For |
| --- | ---: | --- | --- |
| [Sony](sony.md) | 103 | Core, p2, WindowInput, saves, Audio, `igAdx`, `main` | 62 of the kernel (threads, semaphores, files, interrupts, the I/O processor), 14 controllers, 13 memory card, 4 multitap, the rest disc, sound chip and picture |
| [CRI](cri.md) | 67 | `igAdx`, the movie classes, `beCri` | ADX sound, sound banks, Sofdec movies |
| Lua 4.0.1 | 61 | the Lua binding, two by the game | the [scripts](script-engine-lua.md). On the disc they are [byte code](lua-decompilation.md) of this version |
| libpng 1.0.8, zlib 1.1.3 | 25 | `igFileImagePng` | PNG pictures; only libpng uses zlib |
| C and maths library | 57 | nearly all | text, numbers, sorting, trigonometry |
| Metrowerks' runtime | 2 | Core | [start and end of static objects](runtime-metrowerks.md); `new` and exceptions come from the compiler |

## An order that follows from this

What a step needs from a later one is only the two or three functions named above.

1. Core's objects with the maths, and reading `.igb`. Enbaya at any time.
2. Managers, messenger, databases; then the values and the scripts' interpreter. This much runs without a picture.
3. The saves, with files in place of the card.
4. SceneGraph with Attrs, on a renderer of one's own behind `igVisualContext`; the frame loop and the pads.
5. Loading a stage, models with the scripts' functions, then the actors: a stage runs.
6. Text and cursors, then the menus: the largest part, but with the fewest ties to the engine.
7. Sound and movies, behind `igAdx` and the movie classes. Nothing waits for them.

## Open questions

- Which of the classes a stage's file can hold are never in one. Only the files can tell.
- The count sees calls by name. What a manager does through the base class of another (`onMessage`, `begin`, `updateRam`) is not among them, and neither is which class stands behind a virtual call.
