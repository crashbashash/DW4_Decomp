# Digimon World 4: where to begin

These pages say how the game works and how its source is written. All of it was worked back from the American PlayStation 2 version (`SLUS-20836`): its program,
its files and its scripts. What a page is not sure of stands under its "Open questions".

| You want to | Go to |
|---|---|
| know the game: its rules, enemies, items, stages | [Understand the game](#understand-the-game) |
| find your way in the source | [Read the code](#read-the-code) |
| make a game like it in another language, or bring it to another machine | [Write it anew](#write-it-anew) |
| see for yourself that the source is the game, or change it | [Check it and change it](#check-it-and-change-it) |

Looking for one page? The two full lists are [the code](engine/README.md) and [the game's rules](systems/README.md).

## Understand the game

No build and no code needed.

| Question | Page |
|---|---|
| What are the controls, the screens and the places? | [what the player sees](systems/screens-and-places.md) |
| How is a hit worked out, and what does a kill bring? | [combat](systems/combat-damage.md) |
| How does a Digimon grow? | [levels, skills and techniques](systems/techniques.md) |
| How do I get the other 12 Digimon? | [the forms and the quests](systems/digivolution-and-sidequests.md) |
| What does an item do, and what is it worth? | [items](systems/items.md) |
| What can an enemy do, where does it appear, what does it drop? | [enemies](systems/enemy-data.md), [generators](systems/enemy-spawn-system.md), [drops](systems/drop-tables.md) |
| Is it chance? | [random numbers](systems/rng.md) |
| What do I have to do to reach the end? | [the way to the end](systems/critical-path.md), [the story's flags](systems/flags/README.md) |
| What is in a save? | [the save file](systems/save-format.md) |
| Is that a mistake of the game? | [the original's own bugs](systems/original-bugs.md) |
| What does nobody know yet? | [open questions](systems/open-questions.md) |

## Read the code

In this order; after the fourth you can go where you like.

1. [The program as a whole](engine/architecture.md): three layers, and managers that send each other messages.
2. [How it starts, and its frame loop](engine/engine-boot.md), beside [`GameMain.cpp`](../src/game/GameMain.cpp).
3. [The folders of `src/`](../src/README.md).
4. [How the classes are written](engine/classes.md): a class and its header.
5. [Messages](engine/messenger.md), [models](engine/model-controller.md) and [the players' data](engine/game-ram.md): most of the game goes through these three.
6. [How to read a script](../lua/README.md): what happens in a stage is written there, not in C++.

Then by subject: [the engine's core](engine/README.md#core-objects-memory-arithmetic), [pictures](engine/README.md#pictures), [the game's parts](engine/README.md#the-games-parts),
[menus and saving](engine/README.md#menus-windows-and-saving), [sound and movies](engine/README.md#sound-and-movies).

## Write it anew

What one has to know who writes the game a second time, in the order in which one needs it. The source beside it answers what a page leaves out; it says what the original does, down to the last bit. Where a call does something else than it seems to: [calls that mislead](engine/calls-that-mislead.md).

| Step | Pages |
|---|---|
| **What there is, and what falls away.** Not all of the program has to be written again | [the map of the parts](engine/parts.md), [what touches the hardware](engine/platform-boundary.md) |
| **The files.** All of the game's data are objects in one format | [the archives](engine/afs-archives.md), [the `.igb` format](engine/igbinary-format.md), [the classes in it, with every field](engine/reflection-metadata.md) |
| … and what is in them | [models](engine/model-format.md), [skeleton animations](systems/enbaya.md), [textures](engine/textures.md), [sounds](engine/sound-format.md), [the databases](systems/items.md#the-databases), [the save](systems/save-format.md) |
| **Objects.** Who holds what, and when it goes | [ownership](engine/ownership.md), [creating and freeing](engine/objects-and-metadata.md), [what the files set and what stays from before](engine/values-from-files.md), [the lists' own ways](engine/lists-and-strings.md) |
| **Time.** What comes after what in a frame | [the order of a tick](engine/tick-order.md), [the clock](engine/system-clock.md), [changing the stage](engine/stage-loading.md) |
| **Numbers.** Where another machine gives other results | [arithmetic](engine/arithmetic.md), [matrices](engine/matrix-primitives.md), [random numbers](systems/rng.md) |
| **Scripts.** 116 functions, and Lua 4 | [the scripts' engine](engine/script-engine-lua.md), [what each function and name means](engine/script-functions.md), [loading and freeing](engine/lua-loading-ownership.md) |
| **The rules** | [the game's rules](systems/README.md), [actions and when they end](engine/model-actions.md), [walls and floors](engine/hit-land.md) |
| **Pictures and sound** | [how a picture is drawn](engine/drawing.md), [light](engine/p2-lighting.md), [what the vertex programs compute](engine/vu1-programs.md), [the camera](engine/camera.md), [sound](engine/cri-sound.md), [movies](engine/cri-movie.md) |
| **What it does wrong.** Players and scripts may count on it | [the original's own bugs](systems/original-bugs.md) |
| **Comparing** with the running original | [looking into its memory](../testing/README.md), [where the values are](engine/game-state.md), [what the graphics chip received](engine/gs-dumps.md) |

## Check it and change it

| You want to | Page |
|---|---|
| build it and see that it is the game | [quick start](../README.md#quick-start) |
| know why that proves it, and what it cannot prove | [the build that proves the match](engine/matching-decomp.md), [what is compared](engine/compiler-object-verification.md) |
| see how far it is, and the European and Japanese versions | [PROGRESS](../PROGRESS.md), [the other versions](build-system.md#the-other-versions) |
| change a rule, a script, a table, a text or a picture, and play the result | [changing the game](changing-the-game.md) |
| improve the source | [CONTRIBUTING](../CONTRIBUTING.md), then [the build system](build-system.md) and [names](engine/naming.md) |
| know why a function stopped matching | [what the compilers react to](engine/understanding-shapes.md) |
| use a tool | [tools](../tools/README.md), [scripts](../scripts/README.md) |
| write a page or add a file | [the rules for both](conventions.md), [what must never be in it](host-details-policy.md) |
| reuse something | [`LICENSE`](../LICENSE), [`NOTICE`](../NOTICE) |

## Words used everywhere

| Word | Means |
|---|---|
| retail, the original | the game as it was sold, and its program on your disc |
| to match | to compile to the same bytes as the original |
| unit | one source file with everything it includes, compiled in one go ([build profiles](engine/build-profiles.md)) |
| MWCC, b52, b38 | Metrowerks' compiler for the PS2, and its builds 3.0b52 and 3.0b38 |
| Alchemy, Intrinsic | the engine the game is built on, and the company that made it; its classes begin with `ig` |
| Bec, NDMW | the developers' own framework, classes with `be`, and this game on top of it, `beNDMW` ([architecture](engine/architecture.md)) |
| the kit | the headers and libraries a company gave to developers: Intrinsic's, Sony's or CRI's |
| manager, info, ram | what does the work, what a stage's file says, and one running copy of it ([architecture](engine/architecture.md#everything-is-a-managed-object)) |
