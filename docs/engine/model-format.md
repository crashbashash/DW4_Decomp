# Models in the files: meshes, scenes, bones

How a model is stored in an [`.igb` file](igbinary-format.md), how the pieces hang together, and what becomes of them in the running game.

```sh
python3 scripts/igb_models.py NDMW.AFS:621                      # the models of a stage
python3 scripts/igb_models.py NDMW.AFS:621 --out-dir models/    # as .obj files
python3 scripts/igb_models.py NDMW.AFS --check                  # do all models of an archive add up (make rules)
```

## A mesh

```
igGeometry                      a node of the scene; its name is the part's
  _attributes -> igAttrList -> igGeometryAttr1_5
                                 _primType       3 triangles, 4 triangle strips
                                 _numPrims       how many of them
                                 _vertexArray -> igVertexArray1_1
                                                   _numVerts, _vertexFormat
                                                   _vdata -> 20 references, one for each kind of stream
                                 _stripLengths -> igPrimLengthArray1_1, the vertices of each strip
                                 _indexArray  -> igIndexArray, 16-bit numbers of vertices
```

**Without an index array** the vertices are used in the order they are in. The strips follow each other: a strip of length *n* takes the next *n* vertices and makes *n* - 2 triangles. In a list, three vertices
each make a triangle.

**With an index array** the same rules go for the indices. Of 196,766 meshes on the disc only 111 have one, in twelve large files of the dungeons (entries 327, 335, 342, 349, 471, 479, 548, 556, 679, 695, 716 and 744 of `NDMW.AFS`).

The first two vertices of every second triangle of a strip change places, so that all face the same way.

A mesh does not name its texture. That is on an attribute set above it ([textures](textures.md#two-ways-to-a-mesh)).

The names are those of the program the models were made with: `pCylinderShape3`, `M_BK17v1_barrelsShape`, `polySurfaceShape38`. About a fifth of the meshes have none.

## Streams

Which streams a vertex array has is said twice, by the references that are set and by the bits of `_vertexFormat` ([igVertexArray.h](../../include/dw4/gfx/igVertexArray.h), [igVertexFormat.h](../../include/dw4/gfx/igVertexFormat.h)). Both
agree in every file.

| Reference | Stream | Bytes a vertex | Format bits |
| ---: | --- | ---: | --- |
| 0 | positions | 12 | 0 |
| 1 | normals, of length 1 | 12 | 1 |
| 2 | colours: red, green, blue, alpha | 4 | 2 |
| 3–6, 7–10 | blend weights and bone numbers in the older array class; here they are in `_blendWeights` and `_blendIndices` | 4, 1 | 4–7, 8–11 (how many) |
| 11–14 | texture coordinates, a reference for each set | 8 | 16–19 (how many) |
| 15, 16, 19 | size, middle and rotation of point sprites | | 20–21, 24 |
| 17, 18 | binormals, tangents | 12 | 22, 23 |

What the files have:

| Format | Streams | `NDMW.AFS` | `AREA.AFS` |
| --- | --- | ---: | ---: |
| `0x1` | positions | 5,873 | 143,227 |
| `0x3` | positions, normals | 2 | 0 |
| `0x7` | positions, normals, colours | 333 | 0 |
| `0x10001` | positions, texture coordinates | 27,026 | 7,728 |
| `0x10003` | positions, normals, texture coordinates | 11,804 | 297 |
| `0x10111`, `0x10113`, `0x10223` | the same with one or two bones a vertex | 476 | 0 |

So most meshes have no normals: they are not lit. The 333 with colours are copies of 16 meshes, mostly in one flat colour, and have no texture. The vertex colours a running game shows come from the [lighting](p2-lighting.md).

Alpha is 255 for opaque in the file and halved on loading, like a palette's.

`igVertexArray2`, a newer class with one `igVertexData` per stream, is in the engine and in no file. `igVertexArray2Helper` reads one; when it finds another kind of list than it expects, it reads from address 16.

## Scenes

An `igSceneInfo` has a name (`Ogremon`, `Goblimon`, `Slope`) and a `_sceneGraph`, the node at the top. Beside it are `_sceneGraphList`, a list of nodes, and `_cameras`, the paths to the cameras. The nodes are `igTransform` (a matrix, rows first, the translation in the last), `igSwitch`, `igLod`, attribute sets and `igGeometry`,
with their children in an `igNodeList`. `stag0102` has 18 scenes, 11,736 nodes and 2,724 meshes.

A model's root is a `beModelCtrlNode2`, an `igTransform` with the model's own clock. The [model controller](model-controller.md) finds it by name.

## Figures with bones

A figure is an `igLod` with an `igActor` for each distance:

```
igLod -> igActor
           _appearance -> igAppearance -> igSkin -> igBlendMatrixSelect
                                                      its children are the skin's meshes
                                                      its attributes the texture and the material
           _boneMatrixCacheArray    the bones' matrices of the moment
           _blendMatrixCacheArray   the same, for the vertices
```

A player's three are 3,580, 2,018 and 354 vertices (`P_susanoo_Skin0Shape1`, `2`, `0`). The textures hang on the `igBlendMatrixSelect`, not on the meshes.

Most figures have one bone for each vertex, and its weight is 1. The arrays for two bones are used by few. A vertex's bone number counts within the figure's matrices; an `igBlendMatrixSelect` can hold a list that translates it.

The bones move with [Enbaya animations](../systems/enbaya.md) or key frames (`igTransformSequence1_5`), which a node takes through `_transformInput`. `p2UploadBlendMatrices` sends the matrices to the VU1 programs, which move the vertices
([skinning](vu1-programs.md#skinning)).

The result is computed anew for each picture, from the animation on: changing a matrix or a vertex in the memory of a running game does not show.

## In the running game

* The objects are the file's, with pointers in place of numbers. A list's pointer leads to the first entry; the vertex array's `_vdata` leads to 20 pointers.
* The engine releases the vertices of some meshes when the renderer has its own copy. Then `_vdata` and `_numVerts` are 0, though the mesh is drawn.
* The game makes meshes of its own, with formats the files do not have: `0x220005` is point sprites with colours and two sets of texture coordinates.
* The classes of the running objects can be told by their vtable, but not those of the lists, which have no type record ([reading objects from memory](reflection-metadata.md#7-live-objects-an-objects-class-is-its-0-vtable-pointer)).

Compared with the running game, 450 of the 549 meshes of `stag0102` are in one image byte for byte, the
others belong to parts that were not loaded.
