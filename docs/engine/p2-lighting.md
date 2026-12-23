# Light: from a stage's lights to a vertex's colour

From the lights in a stage's file to the colour of a vertex.

## A stage's lights

Lights are `igLightAttr` objects in the stage's [file](igbinary-format.md) (`scripts/igb.py FILE --lights` lists them). A stage usually has three:

| Kind | Colours | |
| --- | --- | --- |
| directional | ambient only | the ambient light |
| directional | diffuse and specular | the sun |
| spot | white, from 90 above, cone of 30 degrees | for the [shadows](#shadows) |

Most stages have the same ones: ambient (0.4, 0.4, 0.45), sun (0.8, 0.8, 1.1). `stag0101` has (0.5, 0.5, 0.55) and (1.3, 1.3, 1.17). A script can change the colours with `LIGHTCTRL`, and most stages do on arrival, so a running game shows other values than the file.

**Hard and soft light.** The menu's light setting is `LIGHTMODE` in the common part of [`GAMERAM`](game-ram.md): 0 soft, 1 hard. A stage's scripts ask for it (`SYSgetLightMode`), load the [textures](textures.md) painted for it and set the light's colours. For the Main Lobby:

| | Ambient | Sun | Textures |
| --- | --- | --- | --- |
| soft | (0.5, 0.5, 0.55) | (1.2, 1.2, 1.08) | `ls_pack.igb` |
| hard | (0.2, 0.2, 0.35) | (1.1, 1.1, 1.1) | `lh_pack.igb` |

Soft leaves the file's values, hard sets its own; the direction stays the same. The textures make most of the difference. The shadows do not change.

## The rule

A lit vertex gets

    colour = min(1, ambient + sun * max(0, -direction . normal))

where `direction` is the way the light travels. A picture of the running game confirms it for the landscape, crates and barrels, on every vertex to 1/255. The GS receives half of that, at most 127, and doubles it when it multiplies with the texture. Then comes the fog.

Other kinds of light and highlights are described with the [programs](vu1-programs.md#lighting). A mesh without normals is not lit.

## Which program lights a draw

`p2RefreshLightState` ([psx2Lighting.cpp](../../src/engine/psx2Lighting.cpp)) looks at the lights that are on whenever one has changed and picks one of five families of [VU1 programs](vu1-programs.md#lighting):

| Lights | Programs |
| --- | --- |
| up to four directional | `INFINITE_4` |
| more directional | `LIGHT_N_…_DIRECTIONAL` |
| one point light, or up to eight, no highlights, no cone | `LOCAL_OBJ`, with the lights brought to the model |
| the same with the registry setting `useEyeLocalLight` | `LOCAL`, with the vertices brought to the eye |
| a cone | `SPOT`, unless `useSlowSpotLight` is set |
| anything else with a point or spot light | the general program, `LIGHT_N_POSITIONAL` |

Lights that only fade in proportion to distance and have no ambient colour take a shorter variant (`LINEAR_ATT`). Within a family the variant depends on which material colour the vertex colour replaces. The game never asks for that.

A third setting, `useCpuLightLoading`, lets the CPU turn the lights.

The lists of lights are filled while a picture is drawn and empty between pictures. A savestate is taken between them and shows no lights.

## A fault: lights that turn again

The VU1 program that brings the four directional lights from the eye to the model (`CALC_INFINITE_4`) writes the result over what it read. That is right once for each set of lights sent. But it runs before every draw that follows *any* new matrix, and a new matrix sends the lights anew only when it is the model-view matrix. (`p2UpdateLights` also sends them, before the next draw: when a light, the material or the mode has changed, and when other programs move the lighting block in VU1 memory.) When a texture matrix changes in
between, the lights are turned a second time by the same matrix, a third time with the next one, and so on.

So under a node that changes the texture matrix, the light on a mesh depends on how many such changes came before it. In `stag0001`, the practice stage, parts of the floor are lit from odd directions for that reason: four groups of meshes have turned lights 0, 1, 2 and 3 times too often, and the colours computed that way are
those of the game to 1/255. No other place where it shows has been found.

## Shadows

A stage's `igProjectiveShadowShader` draws the shadow of a figure into a texture of 256 x 256 seen from the spot light, and lays it over the ground. In the shadow the ground keeps 0.4 of its colour (`_shadowFactor`; 97 of the 98 files with such a shader have this value, one has 0.1). The files ask for a blur, and the game turns it off (`beShadow01.cpp`).
