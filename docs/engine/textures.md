# Textures in the files, and on the meshes

How the game's textures are stored and how they reach the meshes.

## In the files

A texture is an `igTextureAttr` with an `igImage`, the image has a palette (`igClut`), and pixels and palette are memory blocks of the [`.igb` file](igbinary-format.md). All 25,917 images in the game's files have the same form:

* one byte a pixel, a number in the palette; rows from top to bottom, the first one at `v = 0`; no gaps between rows;
* 256 palette entries of four bytes: red, green, blue, alpha.

Alpha 255 is opaque in the file. The GS takes 128 for opaque, so a palette's alpha is halved when it is loaded (`igClut::scaleAlpha`), and 128 is what a running game has in memory.

`_pNameString` is the name of the picture the texture was made from (`P12W00.png`). It is empty for some. `scripts/igb.py` lists and exports them:

```sh
python3 scripts/igb.py NDMW.AFS:625 --textures
python3 scripts/igb.py NDMW.AFS:625 --texture P12W00.png --png P12W00.png
```

Most are copies: there are 1,690 different pictures. [`make mod-pictures`](../changing-the-game.md#changing-a-picture) writes them all, to be painted over.

## Two ways to a mesh

**With the mesh.** An attribute set (`igAttrSet`) above the mesh holds an `igTextureBindAttr`, and that the texture. The crates and barrels, the enemies and the menus are done this way.

**By name, for the light.** A stage's landscape has two sets of textures, one for each setting of the menu's light mode, in `lh_pack.igb` (hard) and `ls_pack.igb` (soft). They have the same names and different pixels, as the shadows are painted
in. The stage lists which attribute set wants which name (`beTextureCtrlAttr`), the pack which texture has it (`beTextureCtrlData`), and [`beTextureCtrl`](../../src/game/beTextureCtrl.cpp)
brings them together in its first frame: it takes the binding out of the set and puts a new one in. So the landscape's textures are not in the stage's own file. There are 32 such pairs of packs.

## Materials of the landscape

The attribute sets of the landscape bind a texture and set the drawing modes: blending, culling, depth writing, texture matrix. They have no material colour (`igMaterialAttr`, `igColorAttr`), so any difference in
colour between two meshes is in the light or the texture.

Blending is on for much of the ground, and changes nothing: the palettes' alpha is opaque throughout, so the result is the texture.

## Loading into the GS

`p2LoadTexture` only makes the record of a texture: its format and how much of the GS's memory it needs. It gets its place and is sent there when it is first used in a draw. `igPsx2VisualContext` keeps a table of the textures that are there; a stage uses about 50 at a time. What the renderer draws into (a
shadow, a copy of the screen) becomes a texture the same way, with its pixels already in place.
