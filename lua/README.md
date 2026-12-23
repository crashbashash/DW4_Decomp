# The game's scripts

Scenes, talks, doors, shops, enemies and the damage of a hit are written in Lua 4. A folder is a stage, a file is one script. The words the players read are not here ([texts](#texts)).
This page explains what comes up again and again. Which folder is which place, and how our file names are made: [the script tree](../docs/engine/lua-tree-layout.md). All functions of `be:`, the kinds of hits and what the names mean: [functions and names](../docs/engine/script-functions.md). What is different from Lua 5: [the scripts' engine](../docs/engine/script-engine-lua.md).

## An example

`02-valley-overworld/01-stag0101-valley-entrance_e614/008-exit-to-dng101b1.lua`:

```lua
-- matz00.lua
-- Exit to dungeon 1: when all players stand in the area and no scene is playing, asks whether to go to dng101b1.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70029 = "STCHGFONT00/font00/I<32>"
    funcStageChange("dng101b1", 0, mswk70029, 2)
else
end
```

It belongs to an area on the ground (`mat…`). When all players stand in it and no scene is playing, the game asks whether to go to `dng101b1`, with text 32 as the question.

## When a script runs

**The first line of a script has the names its developers gave it**, such as `-- matz00.lua`. The game and the other scripts call it by them; the file names are ours. A script with several names is called for several things (`-- hit_e_nume.lua, hit_e_goburi.lua`).
**Below it one or two sentences say what the script is for.** They are ours, written from the script's text and its place in the stage. `lua/` is generated: they are corrected in [`data/script-notes.tsv`](../data/script-notes.tsv), the notes further down in a script in `data/script-inner-notes.tsv`, then [built again](../docs/engine/lua-decompilation.md).
To find the next script, search for its name **in the same stage's folder**: `grep -l "^--.*quest03.lua" lua/01-lobby-hub/02-*/*`. The beginning of the name says when it runs:

| Name | Runs |
| --- | --- |
| `func`, `boot` | first in every stage: the helpers `func…`, then the list of files to load. Lua starts empty each time, so no variable outlives its stage |
| `start`, `first` | when the files are there; then when the stage begins |
| `mat…` | when a player enters **or leaves** an [area](../docs/engine/material-contact.md). By use: `matz` exits, `matg` starts enemies, `matx` pads for the Gate Disk, `matc` pads and healing places, `maty` walls; `mate`, `matf`, `matt` various |
| `hit_<model>` | when that model is hit. Works out the damage. **`hit_n_…` is how one talks to a person**; it calls the talk, `n_<person>_<nn>` |
| `gene<nn>`, `gbox<nn>` | when the group `GENE-<nn>` or `GBOX-<nn>` is finished: opens the door, sets a flag |
| `<word>_<model>` | when a [sequence](../docs/engine/model-controller.md) of the model calls it: `ded_` dies, `brk_` breaks, `off_` goes off, `bht_` a bullet or blow lands |
| `gatedisc`, `txt_…` | when the Gate Disk is used; when a window needs its texts |
| others (`quest03`, `treasure01`, `bML01020`) | when another script names them |

Many stages have the same script, each its own copy.

## Now, or in a scene

```lua
be:sd("HITLANDMODEL", "hitlift01z01", 0, "OFFHIT")
be:DMchkSD("MODELCTRL", "g_lever01z01", 0, "ISSEQNAME", "SQ_SWON", "!=0")
be:DMsetSD("MODELCTRL", "g_lift01z01", 0, "SQ_SWON", 20)
be:DMrun()
```

* `be:sd(group, name, number, message, value, delay)` sends a [message](../docs/engine/messenger.md) at once, or `delay` frames later (60 are a second). The number tells copies of a model apart; -1 is all of them, a name of `nil` is any.
* `be:DMsetSD(…)` puts the same message on the list of a [scene](../docs/engine/demo-manager.md). `be:DMrun()` ends the list and starts it. The script does not wait for it.
* `be:DMchkSD(…, "!=0")` makes the scene wait **as long as** the condition holds. Here: while the lever is still moving.
* `be:DMsetLua("quest03.lua")` runs that script when the scene gets there.
* `be:DMswtSD(…)`, `be:DMcase(n)`, `be:DMswtEnd()` go on by the answer to a message, mostly the line a player chose; the first line is 0.

## Usual lines

| Line | Means |
| --- | --- |
| `if 1 == 1 then` | nothing, it is always true |
| `be:DMgetCount() == 0` | no scene is playing; keeps one from starting twice |
| `be:MATisPlayer() == 1`, `MATisAllPlayer` | somebody is in the area; everybody is |
| `be:MATgetPlayerMatStat(i)` | player `i`: 0 outside, 1 leaving, 2 entering, 3 staying |
| `be:FLGisOn(38) == 0`, `be:FLGset(38, 1)` | a story flag: [what each one means](../docs/systems/flags/flag-meanings.md). Flags 100 to 299 belong to the dungeon or quest the party is in and mean something else in each; the start of another one clears them (counter 2 remembers which it is) |
| `be:SYSctlDeviceFolder("IS", …)` | whether a player has an item; `"SET"` gives it, `"CLR"` takes it |
| `for playerIndex = 0, 3` with `SYSisJoinPlayer` | for each player in the game |
| `be:MDL…`, `be:BLT…`, `be:BLP…` | the model the script was called for; a player's hit on it; an enemy's hit on a player |

## The functions seen most

Those above, and these. All 109, with their arguments: [functions and names](../docs/engine/script-functions.md).

| Function | Does |
| --- | --- |
| `CFLsetName(file)` | adds a file to those the stage loads |
| `TXTgetCallNo()` | which text a window has just asked for (scripts `txt_…`) |
| `MDLsetSeq(sequence)`, `MDLsetSD(message, value)` | the model plays a sequence; gets a message |
| `MDLgetRamNo()` | which copy of the model it is, from 0; for a player his number |
| `MDLgetHp()`, `MDLaddHp(-n)` | its hit points; takes `n` of them |
| `MDLisLive(name, number)` | is that model there |
| `MDLsetDMGTurn(0)` | it does not turn towards the one who hit it |
| `BLTgetAttributeStr()` | the element of the hit: `common`, `fire`, `ice`, `thunder`, `dark` |
| `BLTgetAttackDownTime(what)` | what the technique Freeze does to it, and for how long |
| `BLTcalcSkillUp(…)` | the player's skill with the weapon or technique grows |
| `SYSgetPlayerName(p)` | the player's model, such as `p_agumon` |
| `SYSctlPlayer("HP", "GETMHP", p, 0)` | HP, MP, experience of a player |
| `COUNTERget(n)` | one of 16 saved numbers |
| `MsgBox(text)` | the developers' own warning; shows nothing |

## Who gets the messages

| Group | Is, and is told |
| --- | --- |
| `MODELCTRL` | models: `GENERATE` appear, `SQ_…` play that sequence, `ISRUN` is it there, `ISSEQNAME` is it playing this |
| `GENERATER` | [groups of enemies](../docs/systems/enemy-spawn-system.md) (`GENE-04`) and of boxes: `START`; `STOP` make no more; `STOPREVERS` also take the living away and count them as still to come |
| `HITLANDMODEL` | invisible walls and floors: `OFFHIT` one can pass, `ONHIT` one cannot |
| `PLAYER`, `ENEMY` | `OFCTRL` stand still, `ONCTRL` act again |
| `TEXTCTL` | [texts](../docs/systems/font.md): `TEXTSET`, `SWITCH` with `SET` (show) or `CLR` (hide), `COLOR`, `ALIGN` |
| `SELECTCTRL` | [a cursor, or waiting for a button](../docs/engine/selectctrl.md): `GENERATE`, `ISEND` is it gone, `GETSELECT` which line, -1 for cancelled |
| `LAYERCTL` | layers of the picture. `WN00` and `WN01` hold the players' displays and are hidden in scenes |
| `SUBWND` | [shops and the status screen](../docs/engine/service-menus.md) |
| `STAGECTL`, `PLAYERPOINT` | `NEXTSTAGE` go to a stage, `PADINPUT` input on or off; `SETGENERATEPOS` at which entrance |
| `CAMERA`, `LIGHTCTRL`, `SOUND` | `SETDEMOCAMERA` a scene's camera, `SETBOXCAMERA` the usual one, `SHAKE`; `SETCOLOR`; `PLAY`, `BGMSTOP` |
| `MATCTRL` | the areas: `PAUSE`, `RESTART` |
| `METERCTRL`, `NUMBERCTRL`, `GAMERAM` | a bar, a number on the screen; `ADDHP`, `ADDMP` |

Sequences: `SQ_WAIT` stand, `SQ_TALK`, `SQ_OPEN` and `SQ_CLOSE`, `SQ_SWON` and `SQ_SWOF` switch on and off, `SQ_SILENTON` be on already (the flag was set earlier), `SQ_POWERON` begin to work, `SQ_ENTR` come, `SQ_EXIT` go, `SQ_ERAS` vanish; `SQ_SDMG`, `SQ_MDMG`, `SQ_LDMG` a small, middle, large hit. `SQ_BLOUT30` makes the screen dark, `SQ_BLIN30` light again.

## Helpers

Each stage has them in its `…-function-library.lua`.

| Function | Does |
| --- | --- |
| `funcOpenMessage`, `funcOneMessage`, `funcChoiceMessage`, `funcCloseMessage` | a talk: open the window, show a page and wait for a button, offer choices, close |
| `funcStageChange(stage, entrance, text, …)` | asks whether to go there, and goes |
| `funcStageIn`, `funcPlayerSet` | the players' entrance; puts everybody who plays into the stage |
| `funcStartLayerSet`, `funcFirstLayerSet` | input off; loading picture away and all layers visible |
| `funcSecurityGate`, `funcHealGate` | the pad for the Gate Disk; a healing place |
| `funcTechWazaHitCheck` | was the hit a technique with an effect on the state, such as Freeze, sleep or bind (kinds 40040 to 40099) |
| `PintmessOpen` (Digimon City only) | the name of a point on the floor, for each player who steps on it |

## Texts

`mswk70029 = "STCHGFONT00/font00/I<32>"` is window, line in it, and **number of the text**. The numbers belong to the stage. The words are on the disc: `make mod-tables` writes them to `tables/texts/`, where the name `mswk70029` finds them ([changing the game](../docs/changing-the-game.md)).
`TALKFONT02` is a talk with a person, `TALKFONT01` a message without one, `TALKFONT03` the speaker's name, `STCHGFONT00` the question at an exit, `POINTFONT00` the name of a point. Other values: `I<…>` whole number, `F<…>` with decimals, `V<x,y,z>` a place, a direction in degrees or a colour.

## Names

* `n_` person (`n_…ic` its picture), `p_` playable Digimon, `e_` enemy, `f_` boss or a part of one, `g_` device or object of a stage, `x_` effect or bullet, `i_` window, bar or sign on the screen, `j_` pictures of menus and maps, `r_` trolley, boat, rails and the like, `doorwall…` and `hit…` invisible walls. `h_` the four Digimon one chooses from at the start; no script names them.
* **`g_` on a variable** (`g_talk`, `g_GateOn`) is something else: the scripts' own globals, good until the stage is left.
* `mswk…` a text, `func…` a helper. `local_4`, `arg_0`, `count2` are ours: the game does not keep names of locals.
