# What one sees from switching on to the lobby

What the player sees before the game begins, and what drives it. How the program itself starts is in [engine boot](engine-boot.md).

Intrinsic Alchemy and the makers' logos → the cards "DIGIMON WORLD" and "DIGITAL MONSTER" → the opening movie → the title → "Press START button" → Game Start or Option → [the load screens](load-screens.md) → the lobby.

## Every screen is a stage

There is no program for the menus apart from the game's. Each screen is a [stage](stage-loading.md) like those of the world, with a scene and scripts, and its last script asks for the next one:

```lua
be:DMsetSD("STAGECTL", nil, -2, "NEXTSTAGE", "stagis09", 0)
be:DMrun()
```

| Entry of `NDMW.AFS` | Scripts | Stage | Next | |
| --- | --- | --- | --- | --- |
| 800 | `menu-database` | `stagIS07` | | the [databases](../systems/items.md) and the font |
| 802 | `bandai-logo` | `stagIS08` | `stagIS09` | logos; run by `beNDMWLogo` |
| 804 | `opening` | `stagIS09` | `stagIS10` | the opening movie |
| 806 | `title-screen` | `stagIS10` | `stagML11` | the title; run by [`beNDMWTitle2`](title-menu-controller.md). Also the art of the options and load screens |
| 808, 810, 812 | `character-select-1` to `3` | `stagIS11`, `12`, `13` | | |
| 814 | `endroll` | `stagIS20` | | the staff |

The first file, `ndmw.igb`, asks for `stagis08`. Names are written in small letters in the scripts and in capitals in the program; both find the file. `IS` marks interface scenes and `ML` menus. The [debug menu](../systems/dev-stage-debug-menu.md) lists the same stages.

The movie can be skipped with START or cross.

## The title comes up

| Time | On the screen |
| --- | --- |
| 0 s | black, on which glowing blue lines grow into a ring of runes |
| 2.5 s | the lines turn white, with a flare in the middle |
| 3.5 s | a white flash; behind it a tunnel of rings, the logo, the copyright and "Press START button" |

All of it is the model `j_startback`, whose sequence `SQ_OPEN` runs once and goes on to `SQ_WAIT`. The script `004-layer-setup-sq-open.lua` starts it, waits for its end and sends `TITLE2 RUN`. Before that the title does not look at the pad, so **this opening cannot be skipped**. The flash is part of the model. The script has a second one,
`SQ_WTIN60`, which plays only when `SYSgetArea()` is 0; the American version returns 1.

`i_fadewn01` is the model for all fades: joint 45 is a white sheet, joint 5 a black one, and its sequences are named by colour, direction and frames (`SQ_BLIN30`, `SQ_WTIN60`).

"Press START button" and the two rows of the menu are never there together. They are two models, `j_startmenu01` and `j_startmenu02`, beside `j_startlogo`.

## How a flat screen is made

Logo, menu and windows are models as well, in entry 620 of `AREA.AFS` (title) and entry 806 of `NDMW.AFS` (options, load screens).

* One unit is one pixel of a screen of 640 x 448. The origin is the middle and y points up. The larger z, the nearer.
* **Every part is moved by a sequence.** Its resting matrix in the file has zeros and is a placeholder: the place counts at which the sequence has scale 1. A part whose sequence is not running has scale 0 and is not drawn.
* A window has one node for each pass of its sequence, 15 frames apart: opening, resting, closing.
* The four panels of the load screens are one model in grey; only the 256 colours of their textures differ. The portraits are figures (`igActor`), not pictures.
* The texts' colour, 0.9 with alpha 0.95, is set on the 265 texts alone. The other pictures are drawn as they are.

## The title's background

`j_startback` is a real scene in perspective, seen along its axis from (0, 0, 730). The camera is `entry` of the title's file. It has a path and does not move. The dome of the stage `stagML11` stands behind it.

Measured on frames of the original, for anyone who draws this scene:

* **Blending differs by mesh.** Most are laid over what is there; `polySurfaceShape101` and `104`, `pCubeShape3` and `pCylinderShape6` to `8` are added. The attribute stands at the mesh or at the nearest node above it.
* **The tunnel is there from the start, and hidden.** It is drawn first, and `pCubeShape8`, `4` and `7` are painted over it until the lines are done. It is not switched off, and neither alpha test, depth nor culling hides it.
* **The lines grow by moving the texture.** Eight nodes have an `igTransform` with `_target` 9, which moves the texture and not the mesh.
* A sequence may move, turn or scale only (`_drivenChannels`: 1, 3, 8, 9). A missing scale is 1, not 0. Times are in nanoseconds.
* The texture repeats, and is not mirrored. Alpha 128 is full. A pixel is dropped below an alpha of 0.6 in the tunnel and of 0.1 elsewhere.
* The tunnel fades to white between depths 100 and 2,000, linearly. Anything with a corner beyond 2,048 is left out.
* The picture sits 0.87 pixel lower than the calculation gives.

## A new character

Creating one writes nothing to the memory card. The four Digimon begin at level 1, each with 230 points between them: Dorumon 170 HP and 60 MP, Agumon 180 and 50, Veemon 160 and 70, Guilmon 150 and 80.

## Open questions

* **How the background is lit.** Its colours fit a light from (0.3, 0.41, 0.86) with a base of about one half, but the file has no light for it. The fit is off by 17 of 255 levels on average.
* How the dome of the stage gets its tone; its file has neither lights, colours nor textures.
* Frames were taken between 1.8 and 2.0 seconds and after the title was up. The first 1.8 seconds have not been compared.
