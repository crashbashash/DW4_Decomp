# What the VU1 programs compute

The renderer's vertex work, from object space to the finished GS packet, runs in VU1 programs, and this page gives their
rules: what each program reads, what it writes and what it computes. The programs, their sizes and the features they stand
for are in [`vu1-microcode.md`](vu1-microcode.md); how the EE picks them and fills their memory is in
[`p2-renderer.md`](p2-renderer.md) and [`p2-lighting.md`](p2-lighting.md).

Every rule here was checked: the program from the executable, run in a small model of the VU1 on random batches, gives the
result the rule gives. That covers every program but `EXECUTE_SWITCHCONTEXT` and `EXECUTE_ENDSTAGE`. What the model cannot
show is which programs a scene uses.

Their source is in `src/engine/gfx/vu1/` ([assembly sources](assembly-sources.md#the-vu1-microcode)). `programs.tsv` there
lists the programs in the order of the image. Near-copies share a source and differ by its options: `trans_mvps_texture.vsm`,
for one, holds eight programs. Every source starts with what its programs read and write and which options they take.
`vumem.inc` names the data memory below, `vuflags.inc` the flags.

A position is a row of four numbers and is multiplied from the left: `p * M`. Texture coordinates have four components on
the way: s, t, 1/w and the fog.

## Reading a source

A line is a pair that runs at once: the upper instruction calculates with floating-point registers, the lower one loads,
stores, counts, divides and jumps. The syntax is in [assembly sources](assembly-sources.md#the-vu1-microcode). What a reader
has to know of the machine:

* **Both read first.** The lower instruction reads its registers before the upper one writes. A store beside a
  multiplication into the same register stores the old value.
* **The pair behind a jump still runs.** The sources leave a line empty after it.
* **Results take four pairs.** An instruction that needs a floating-point register too early waits by itself. Nothing waits
  for the flags: `FSAND`, `FMAND`, `FCAND`, `FCOR` and `FCGET` see those of the instruction four pairs back. That is what
  most rows of `NOP` ahead of them are for. `vuflags.inc` names the masks.
* **Q and P are late, too.** `DIV` takes seven pairs, `ELENG` and its kin many more. `WAITQ` and `WAITP` wait; a program that
  reads Q or P without them gets the result before, and several loops count on it.
* **`ACC` stays.** `MADD` and `MSUB` add to it without changing it. The viewport and fog programs set it once ahead of
  their loop.
* **Numbers of 15 bits.** `0x7fff` and then 1 more makes the bit `0x8000` of a GIF tag.

A register is named where its use starts, so one can have several names in a file, one after the other. Some hold for all:

| register | name | holds |
| --- | --- | --- |
| `VI01` | `chain` | the place in the function table. Only `VI01` takes the result of `FCAND` and `FCOR`, so a program that tests clip flags puts it aside at `0x4d` |
| `VI02` | `left` | vertices still to do |
| `VI03` | `batch` | the batch buffer |
| `VI04` | `next` | the next program's address |
| `VI15` | `return` | in a routine that is called, the way back |
| `VF00` | | 0, 0, 0, 1. `VF00x` is the 0 and `VF00w` the 1 of many instructions |

A loop has several vertices in work, each at another stage: the pairs ahead of it bring the first ones in. The number behind a
name tells them apart: `position0` and `position1` are two vertices, `toLight`, `toLight1` and `toLight2` one value at
three stages. Where the lines of two options differ only in their order, they do the same.

## VU1 data memory

Addresses are in quadwords.

| address | holds | written by |
| --- | --- | --- |
| `0x00` | model-view matrix, four rows | `p2SetMatrix`, slot 0 |
| `0x04` | model-view times projection, or the matrix to the screen (below) | the `CALC` programs |
| `0x06` | the normal matrix, three rows | `CALC_NORMAL_MATRIX` |
| `0x0c` | projection matrix | `p2SetMatrix`, slot 3 |
| `0x10`, `0x14` | the matrices of slots 4 and 5 | `p2SetMatrix` |
| `0x18`, `0x19` | GIF tags | `p2SendGifTags` |
| `0x1b` | the current colour | `p2SetColour` |
| `0x1c` | x: half the sprite size | `p2SetSpriteHalfSize` |
| `0x1d` | colour scale | `p2SetColorScaler` |
| `0x1e` | the fixed-point offsets of positions, normals, texture coordinates and weights | `p2UploadComponentOffsets` |
| `0x1f` | fog scale, offset and enable | `p2UploadFog` |
| `0x20` | clip result (below) | the `TRANS` programs |
| `0x21` | function table 1 | `p2SendRenderState` |
| `0x27` | the lighting functions' table | `p2SendRenderState` |
| `0x2b` | x: program to run ahead of the draw's; y: the particles' time; z, w: the span of ages drawn | `p2CallDisplayList`, the particle programs |
| `0x2c`, `0x2d` | viewport scale and offset | `p2UploadViewport` |
| `0x4a` | positions, normals, colours, texture coordinates: offsets in a batch buffer | `p2SendVuBufferLayout` |
| `0x4b` | x, y: blend weights and indices, offsets in a batch buffer; z, w: addresses of the lighting block and the blend matrices | `p2SendVuBufferLayout` |
| `0x4c` | x: the output's offset; y, z: addresses of the two batch buffers | `p2SendVuBufferLayout` |
| `0x4d` | x: the place in the function table, while a program needs its register | the programs |
| `0x4e` | function table 0, twelve quadwords or more | `p2SendRenderState` |
| behind it | the lighting block, the blend matrices, the two batch buffers | placed by `p2LayoutVuBuffers` |

The first quadword of a batch buffer holds the vertex count (x) and the strip count (y). `EXECUTE_PATH` writes the
addresses of the four main arrays into the second. The arrays start at quadword 18, one quadword a vertex. Programs that
make a packet build it at the output's offset, and a strip's tag lies up to sixteen quadwords ahead of the positions.

## Chains

A batch passes through a chain of programs. Each reads the next one's address from the function table and jumps there, so
any of them can be left out or exchanged. `EXECUTE_PATH` starts the chain of table 0 for a batch, `EXECUTE_RENDERLIST`
does the same after a program of its own from `0x2b`, and `EXECUTE_PRE_PATH` starts the lighting functions at `0x27`,
which make matrices and move lights and need no batch. `EXECUTE_END` sends an empty packet and stops. `XGKICK_GS` sends
the batch buffer itself as a packet, which is how GS registers are set. `EXECUTE_NOP` goes on to the next program.

Between programs the arrays stay where they are: a program writes its results over what it read. Most work on two or four
vertices at a time, so they write up to three vertices more than the batch has. `LIGHT_INFINITE_4_MC_AD` always writes four
more.

## Variations of a few programs

Most programs are variations of another. Compared by instruction names, 112 of the 175 ranges of code share at least
70 % with an earlier one; that leaves 63 families, 28 of them with one program. Byte for byte, 55 % of the pairs lie in
runs of eight or more that already stood earlier in the image. `CLIP_TRIANGLEFAN` and `CLIP_TRIANGLESTRIP` are the same
throughout.

The suffix `_MC_` names the material colour the vertex colour replaces (`p2SetLightingMode`): `A` ambient, `D` diffuse,
`AD` both, `S` specular, `E` emission. The five `LIGHT_N_SPOTLIGHT_MC` programs differ in nothing else. Each reads the
material's colours from the lighting block, and the replaced one from the vertex colours instead:

| quadword of the lighting block | holds | read from the vertex by |
| --- | --- | --- |
| 2 | ambient | `_MC_A`, `_MC_AD` |
| 3 | diffuse | `_MC_D`, `_MC_AD` |
| 4 | specular, and the shininess | `_MC_S` |
| 5 | emission | `_MC_E` |

`p2UpdateLights` writes the block in that order, behind the light count (0) and the lighting colour (1).

## A signature

Six programs contain additions whose result goes to `VF00`, a register that cannot be written. They compute nothing. The
registers they add are, in order, `VF09`, `VF14`, `VF20`, `VF18`, `VF09`, `VF14`, `VF19`, `VF09` and `VF03`. Read as
letters of the alphabet, that is INTRINSIC, the name of the engine's maker. `CLIP_SHARED` has it twice; `CLIP_SPRITE`,
`TRANS_MVPN`, `TRANS_MVN` and `TRANS_MP` have it once. `TRANS_MV` has it without the first letter. So people placed these
instructions by hand.

## Matrices

| program | writes |
| --- | --- |
| `CALC_MVP` | model-view times projection, to `0x04` |
| `CALC_MVPS` | that times the viewport's scale and offset, to `0x04`: from object space to the screen |
| `CALC_PS` | projection times scale and offset, to `0x04`: from eye space to the screen |
| `CALC_NORMAL_MATRIX` | the transposed inverse of the model-view matrix's three rows, times the length of the second, to `0x06`: normals keep their length when all axes are scaled alike |
| `CALC_INFINITE_4` | the four directional lights' directions, brought from eye space to the model's, in place |
| `CALC_INFINITE_4_SPEC` | the same, and the half vectors. It takes their z as 1 and does not read the row the EE wrote for it |
| `CALC_POINT_N`, `CALC_POINT_N_LINEAR` | the point lights' positions, brought from eye space to the model's. The two differ in the size of a light's record |
| `CALC_POINT_N_INFINITE_4`, `CALC_POINT_N_LINEAR_INFINITE_4` | both kinds |

The light programs take the inverse of the model-view matrix by exchanging rows and columns, which is right only for a
matrix that turns and moves.

The two matrices at `0x04` and `0x06` overlap: a normal matrix lies over the last two rows of a product. The one program
that wants both is `TRANS_MVPN`. `p2SelectVariantTables` puts it in only when no lighting and no texture-coordinate
program stands between its two features, and `p2BuildFunctionTables` asks for the normals only for lights in eye space and
for the texgen modes 1 and 3. That leaves draws in several passes, which the game does not make (*Several passes*).

## Transforms

| program | positions | also |
| --- | --- | --- |
| `TRANS_MV` | to eye space | |
| `TRANS_MVN` | to eye space | normals times the normal matrix |
| `TRANS_MP` | from eye space to clip space | as `TRANS_MVP` |
| `TRANS_MVP` | to clip space | 1/w and 0 in z and w of the texture coordinates, the clip result |
| `TRANS_MVPN` | to clip space | as `TRANS_MVP`, and the normals |
| `TRANS_MVP_SCALE` | to clip space | as `TRANS_MVP`, and colours times the colour scale |
| `TRANS_CONVERT_MVP_SCALE` | to clip space | the same for colours that are integers |
| `TRANS_SETCONVERT_MVP_SCALE` | to clip space | every colour becomes the current colour times the colour scale |

The clip result at `0x20`: x is not zero when some vertex lies outside a plane, and y has a bit for each plane all vertices
lie outside of. For an odd count the loop takes one vertex too many; its flags are kept out of x, but not out of y.
`TRANS_MVSPRITE_GLOBAL` differs: it tests only the second corner of each sprite, x is 1 when one of these lies outside, and y is
1 when all do, even outside different planes.

The `TRANS_MVPS` programs do the whole way at once: position times the matrix to the screen, divided by w, and the packet
(*Packets*). Nothing is clipped, so they are for draws that need no lighting and no clipping. `TEXTURE` adds the texture
coordinates `(s/w, t/w, 1/w)`; `SETCOLOR` takes the current colour, `SCALE` multiplies by the colour scale, and `NC` loads
no colour at all and sends whatever its register holds, for textures that replace the colour. The `COMPRESS_MVPS` programs
are the same for fixed-point arrays: they take the offset at `0x1e` off each position and texture coordinate first.

`DECOMPRESSION` takes those offsets off in place, for positions, normals, texture coordinates and weights, and leaves an
array alone whose offset is 0. `NORMALIZE_NORMALS` brings normals to length 1, `SCALE_COLORS` multiplies the colours by
the colour scale, `EXECUTE_SET_COLOR` fills them with the current colour, and `EXECUTE_CONVERT_COLOR` turns integer
colours into floats.

## Lighting

A specular power `s^n`, and the falloff inside a spot cone, is always Schlick's fraction `power(s, n) = s / (n - n * s +
s)`. Highlights use the half vector toward a viewer on +z.

### Four directional lights

`LIGHT_INFINITE_4` reads the normals and the lighting block: quadwords 0 to 2 hold the x, y and z of the four lights'
directions, 6 to 9 their colours with the material's diffuse multiplied in, and 14 the ambient light and emission. The
colour it writes is `min(255, ambient + sum of max(0, normal . direction i) * colour i)`, as floats, with the alpha of the
first light's quadword. Four vertices are in its loop at once, so a batch of fewer still gets four colours.

### Any number of lights

`LIGHT_SHARED` holds three programs. The block they read starts with the light count (quadword 0) and the scene colour (1:
ambient light and emission, w the material's alpha), then has a record for each light. All colours are already multiplied
with the material's. The colours come out as floats.

* **`LIGHT_N_DIFFUSE_AMBIENT_DIRECTIONAL`**, directional lights only. A record is the direction and the diffuse colour.
  The colour is `255 * min(1, scene + sum of max(0, normal . direction) * diffuse)`. The alpha, too, is times 255. It
  works on four vertices at a time.
* **`LIGHT_N_SPECULAR_DIRECTIONAL`** adds highlights. A record goes on with the specular colour, the shininess and the
  direction `h` the highlight is measured from. It adds `power(normal . h, shininess) * specular` where `normal . h` is
  above 0. Here and in every program below the alpha comes out times 128.
* **`LIGHT_N_POSITIONAL`** and **`LIGHT_N_SPOTLIGHT`** are one program, for lights of every kind. A record has nine
  quadwords:

  | quadword | holds |
  | --- | --- |
  | 0 | position with w 1, or a direction with w 0 |
  | 1 | ambient |
  | 2 | the attenuation's coefficients `a` |
  | 3 | the spot direction; w the cosine of the cutoff, 180 for a light without a cone |
  | 4 | the falloff |
  | 5, 6, 7 | diffuse, specular, shininess |
  | 8 | not used |

  A light adds `fade * cone * (ambient + diffuse * max(0, normal . l) + specular * power(max(0, normal . half), shininess))`,
  where `l` points to the light. `fade` is `1 / (a.x + a.y * d + a.z * d^2)` at distance `d`. `cone` is `power(c, falloff)`, with
  `c` the cosine between the spot direction and the ray. The colour is cut to 0..1 and multiplied by 255. Four cases
  differ:

  * A vertex outside the cone gets nothing from the light, not even its ambient colour.
  * A vertex that faces away gets the ambient part only.
  * Coefficients that give 0 leave only the ambient colour, not faded.
  * For a direction (w 0) there is no fade and no cone, and `normal . l` is wrong: each of its three products is cut at 0
    before they are added. A component that points away from the light does not count against the others, so the light comes
    out as bright as it should or brighter. The other programs add first.

`p2RefreshLightState` takes the first two for more than four directional lights and no other. The general program lights a
draw with a point or spot light when no faster program fits: specular light on, more than eight point lights, or a
cone while capability 24 is off.

### Point and spot lights without highlights

These programs light with one kind of light each, and the `_N_INFINITE_4` ones add four directional lights. All read a block of one form, which `p2WriteLights` writes for point lights and `p2UpdateLights` for spots: emission (w the number of lights), the material's ambient and diffuse colour, the scene's
ambient light, then the lights, and last the directional lights' rows and colours. The colour starts as emission plus
ambient times scene ambient, and is cut at 255 at the end. A light at distance `d` adds, with `n` the normal and `l` the
direction to it:

| programs | quadwords a light | adds |
| --- | --- | --- |
| `LIGHT_LOCAL_*` | attenuation `a`, position, ambient, diffuse | `(ambient + diffuse * max(0, n . l)) / (a.x + a.y * d + a.z * d^2)` |
| `LIGHT_LOCAL_*_LINEAR_ATT` | position, diffuse with `a.y` in w | `diffuse * max(0, n . l) / (a.y * d)`, no ambient |
| `LIGHT_SPOT_*` | cone, position, ambient, diffuse, axis | `cone * (ambient + diffuse * max(0, n . l))`, no fade with distance |

The cone is `max(c.z, min(1, c.x + c.y * s))`, `s` the cosine between `l` and the light's axis. So it falls off in a
straight line, unlike the general program's.

`LIGHT_LOCAL_OBJ` and `LIGHT_LOCAL` are the same code. For the first the lights are brought to the model's space, for the
second the vertices to eye space.

`LIGHT_INFINITE_4_SPEC` adds highlights to `LIGHT_INFINITE_4`: for each light the vertex faces,
`w.x * h^2 + w.y * h^4 + w.z * h^8 + w.w * h^16` times its specular colour. `h` is the cosine to the half vector, and the
four weights come from the shininess (`p2UpdateLights`). `DECOMPRESSION_INFINITE_4` does the work of `DECOMPRESSION` and
`LIGHT_INFINITE_4` in one.

### The vertex colour as a material colour

In the `_MC_` variants of these programs the vertex colour takes the place of the material colour the letters name. The
only call of `setMaterialColorMode` in the source sets mode 0, which turns that off, so these variants are not known to
run. They differ from the rule in several places:

* `LIGHT_INFINITE_4_MC_A` and `_MC_E` never set the address they write to. It is still the normals' from `EXECUTE_PATH`,
  so the lit colours go over the normals and the vertex colours stay as they were.
* The `LINEAR_ATT` and `LIGHT_SPOT_N` programs with `D` or `AD` multiply each vertex's light with the colour of the vertex
  before it, from the second vertex on.
* The `_N_INFINITE_4` programs with `D` or `E` leave out the scene's ambient light.
* `LIGHT_LOCAL_1` and `LIGHT_SPOT_1` with `D` or `AD` take the alpha of the vertex after.
* The `LIGHT_N_SPOTLIGHT_MC` programs use the attenuation's constant part as the falloff of the cone. Their directional
  lights are right, with a whole dot product. `A` and `AD` take the vertex's alpha, the other three give 0.

Two more oddities are in programs without a letter:

* `LIGHT_SPOT_N_INFINITE_4_NOSPEC` adds ambient times scene ambient again with every spot light, for all vertices but the
  first of a batch.
* In the `_N_INFINITE_4` programs the directional lights' colours have 1 in w, so the alpha grows by the sum of the four
  cosines, at most 4 of 128.

## Skinning

`BLEND_W1` to `BLEND_W4` read the positions, one to four matrix indices a vertex, as many weights, and the blend matrices,
four rows each. They write the sum of `weight k * (position * matrix k)` over the positions; `BLEND_W1` uses its one
matrix whole and reads no weight. The `_NORMAL` variants also turn the normals, by the first matrix alone.

## Texture coordinates

`TRANS_MT_NONPROJECTIVE` multiplies s, t and z, with 1 for w, by the matrix at `0x10` and stores the new s and t.
`TRANS_MT_PROJECTIVE` divides them by the new w.

The `TEXGEN` programs make texture coordinates with the matrix at `0x14`. The texgen mode picks one:

| mode | program | texture coordinate |
| --- | --- | --- |
| 0 | `TEXGEN_LINEAR` | position times matrix |
| 1 | `TEXGEN_SPHERICAL` | a sphere map: with `r` the eye-space ray reflected at the normal, `m = r * matrix`, it is `0.5 + 0.5 * m.xy / length(m + (0, 0, 1))` |
| 2 | `TEXGEN_EYE_MTC` | the position itself; position times matrix goes into the colours, cut to 0..255 |
| 3 | `TEXGEN_EYE_NORMAL` | normal times matrix |

`TEXGEN_EYE_MTC` forgets the cut for the third, fifth, seventh vertex of a batch and so on.

## Fog

The fog programs add a value of 0 to 255 to w of the texture coordinates, from the clip-space w:

| program | value |
| --- | --- |
| `FOG_LINEAR` | `w * scale + offset` |
| `FOG_EXP` | `255 / (1 + 0.24999869 * x + 0.031257585 * x^2)^4`, close to `255 * e^-x`, with `x = w * scale` |
| `FOG_EXP2` | the same with `x = (w * scale)^2` |

The `CLIP_FOG` programs set it for a clipped polygon. The two exponential ones take the VU's own exponential there instead
of the fraction.

## Packets

A `VIEWPORT_KICK_END` program draws the batch, or a polygon of it. It makes `(s*q, t*q, q)` with `q = 1/w` for the
texture, the colour as integers, and the position `p * q * scale + offset` with four bits of fraction, and puts the fog
beside it. Three quadwords a vertex follow the GIF tag from `0x18`, which gets the vertex count.

| program | difference |
| --- | --- |
| `_NOCONVERT` | the colours are integers already |
| `_ARRAY` | a packet for each strip, with the tag that lies ahead of the positions |
| `_SPRITE` | two vertices a sprite, one from each pair of arrays (*Sprites*) |
| `_CLIP` | one polygon from the clipper, with the tag from `0x19`. It returns to the clipper. Two polygons are built one behind the other, then the place is used again |
| `_CLIP_LINES` | the same, with the first vertex once more at the end, for a closed outline |

A fog value of 2048 sets the bit that keeps the GS from drawing the triangle that ends at the vertex. The rejecting programs
below use it.

## Sprites

A sprite is one vertex, its middle. The `TRANS_SPRITE` programs make two corners of it, `position - half size` and
`position + half size` in x and y, and bring them to clip space. The second corner goes over the normals. The corners'
texture coordinates are (0,1) and (1,0), the second in the array of the blend weights.

| part of the name | meaning |
| --- | --- |
| `GLOBAL` | one half size for all, from `0x1c`; otherwise it is x of the normal |
| `XY` | half the width and half the height, x and y of the normal |
| `TEX` | the sprite brings its own texture coordinates, in the two arrays |
| `ROTATION` | six vertices a sprite, two triangles, turned on the screen by the angle in z of the normal. The batch's count becomes six times larger |
| `MVSPRITE` | the position goes through the model-view matrix first, so the size counts in eye space |

The angle of a `ROTATION` program is not the plain one: beyond a quarter turn it takes the sine the wrong way round. The
particle programs write their angles to suit: from -90 to 90 degrees as they are, beyond that a full turn less them.

`CLIP_SPRITE` cuts the two corners at the four sides of the screen's clip volume and moves the texture coordinates in
proportion. It drops a sprite whose corners are both outside the same plane. A sprite that reaches over the near or far
plane stays whole. What is left is packed together under a new count.

## Particles

The `PARTICLE_UPDATE` programs run ahead of the sprite programs. Position, size and colour of a particle each have a
value, a velocity, and, where the batch's third quadword has 1 for it, an acceleration. They store `value + velocity * t +
acceleration * t^2`, the colour cut to 0..255 and its alpha to 128. The time is y of the batch's first quadword, or y of
`0x2b` when its z is 0.

* `ROTATION`: z of the size is an angle in turns and comes out in radians, as the sprite programs want it.
* `LIFETIME`: w of the size and its velocity give an age for the time. A particle is kept when its age lies between the
  batch's life start and life end (`p2DrawParticles`), and `t` is then the age's fraction, so a particle lives again and
  again over a longer span. The rest are left out, the batch gets the new count, and with none left the VU stops.

## Clipping

`CLIP_SHARED` clips the batch's primitives one at a time and draws what is left. It runs behind a `CLIP_` program that
names the kind of primitive: the vertices each has, the step from one to the next, and the strips.

1. When no vertex of the batch is outside the volume (x of the clip result is 0), it returns at once and the batch is
   drawn whole. When all vertices are outside one plane (y is not 0), it draws nothing.
2. For each primitive it tests the three vertices against the clip volume. The volume is larger than the screen, by the
   factor in w of the viewport scale (the guard band). A primitive wholly inside is drawn as it is, and the GS cuts it at
   the screen's edge.
3. A primitive with all three vertices outside the same plane is dropped. So is one with all three beyond the same side of
   the screen.
4. The rest are cut with Sutherland and Hodgman's method, at -z, then +x, -x, +y, -y and +z. A plane is skipped when no
   vertex of the primitive was outside it. After a cut at -z all others are done, since new vertices can be outside any of
   them.
5. A new vertex gets its position, colour and texture coordinates in proportion along the edge, and 1/w in z of the
   texture coordinates. At +z that w is taken 1.0000001 times larger.
6. What is left is drawn as a fan, a line or a point by the programs of function table 1.

A polygon is three arrays of nine quadwords: positions, colours and texture coordinates. Two of them are in use in turn,
one at `0x2e` and one in the batch's normals; `p2LayoutVuBuffers` adds a normals array to batches that have none for this.
A line is cut as a polygon of two vertices, and a point is dropped when it is outside any plane. The tests of step 3
always read three vertices, so for lines and points they take the next vertices along: a line outside the volume can go
through the cut, which then drops it.

The `CLIP_` programs ahead of it only set those numbers. With culling on, a `CULL_` program is called first for each
primitive: it takes the sum of the three edges' cross products on the screen, with the sign turned for every second
triangle of a strip. `CULL_FRONTFACE` lets a triangle through when that is below zero, `CULL_BACKFACE` when it is zero or
above, and `CULL_FRONTBACKFACE` never. It hands on a wrong place in the
table. That does no harm, since the clipped polygon's fog stands ahead of it and only `VIEWPORT_KICK_END_CLIP` follows,
which does not read it.

The `CLIP_TRIVIAL` programs are the quick way without cutting. They mark triangles with the fog value 2048: `REJECT` those
with a vertex outside the volume, `CULLBACK` and `CULLFRONT` those that face the wrong way. They mark all three vertices,
so in a strip the neighbours that end at a marked vertex are lost with it.

## Several passes

The `MULTIPASS_SAVE` programs copy the finished arrays (`NORMAL`: the normals too; `NOCOLOR`: not the colours;
`DRAWMULTIPLE`: the strips' tags as well) to the other batch buffer for the next pass. `MULTIPASS_GOTO` goes back in the
function table for that pass, and `MULTIPASS_OUTPUT_XGKICK` draws the old packet again with new texture coordinates. The
game never draws in several passes ([`p2-renderer.md`](p2-renderer.md)).