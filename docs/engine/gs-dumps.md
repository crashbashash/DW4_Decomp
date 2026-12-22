# Reading a GS dump

PCSX2 can save what the GS receives during a picture: the state it starts with, its 4 MB of memory and all packets (a `.gs` file). It shows what the VU1 programs made of a mesh, before the texture is applied, and so answers questions a
screenshot cannot. `scripts/gsdump.py` reads one.

```sh
python3 scripts/gsdump.py frame.gs.zst --draws           # the draws in order
python3 scripts/gsdump.py frame.gs.zst --groups          # draws by texture and state, with the range of their colours
```

## Which draw is which mesh

* A draw's texture register (`TEX0`) tells the material.
* A triangle strip of the [file](model-format.md) is one packet, and the packets come in the file's order. So vertex *k* of packet *p* is vertex *k* of strip *p*. Only a strip too long for a batch is split, with two vertices repeated. This is safe where texture coordinates are not: a
  barrel of 527 vertices has only 20 different ones.
* Meshes with one colour on all vertices are not lit; those with alpha blending and points inside the screen are the menus and numbers.

## Format

| Vertex register, packed | Bits |
| --- | --- |
| `RGBAQ` | a colour in the low byte of each 32-bit word |
| `XYZF2` | X 0–15, Y 32–47, Z 68–91, fog 100–107 |
| `XYZ2` | X 0–15, Y 32–47, Z 64–95 |

A register written by address (A+D) has the address in the low byte of the second half. As such, `XYZ2` is X 0–15, Y 16–31, Z 32–63.

Positions have four bits of fraction. Take the offset of `XYOFFSET` off, which is (1728, 1824) here. The frame buffers are at 0 and `0x118000`, the depth buffer at `0x230000`.

## The state of a picture in a stage

| Register | Lit meshes |
| --- | --- |
| `PRIM` | textured, smooth colours, fog on |
| `ALPHA` | (source - destination) * alpha + destination, and blending mostly off |
| `TEST` | alpha above 12, depth greater or equal |
| `TEX1` | linear filter. It is set once and not again, so read it from the starting state |

The pixel is then:

    texel * colour / 128, then  p * fog/255 + fog colour * (1 - fog/255)

The fog is on nearly every vertex and differs over a triangle.

## Traps

* **The fog value** is in the last word of the vertex, bits 4 to 11. Taking the top byte of the depth word gives 0 and hides the fog, and the picture then seems to have an extra brightness of its own.
* **The frame buffer** is stored in blocks and columns, not row after row, in the starting state's memory.
* **Weights of a triangle.** The cross product of the edge from the first to the second corner belongs to the *third* corner. Mixing them up mirrors colours and texture coordinates in each triangle, and averages over an area do not show it.
* **The picture in the dump** can be from another moment than its packets while a scene changes quickly. PCSX2's own replay of the dump decides.
* **A dump can hold several pictures.** Compare with the right one.
