# How a picture is drawn

From the scene in memory to the commands for the graphics chips. This page is the upper half, which is the same on every machine; the lower half is the [PS2 renderer](p2-renderer.md).

```
scene graph -> traversal -> sorter -> display list -> igVisualContext -> p2 -> VU1 -> GS
```

Once a frame `igInsightCore::drawFrame` calls two functions of each renderer: `traverse` goes through the scene and collects, `draw` sends what was collected. The scene's renderer is `igViewerRenderer` ([source](../../src/engine/viewer/igViewerRenderer.cpp)); the others clear the picture or show the logo of the first seconds.

## The scene

A scene is a graph of nodes (`igNode`). A stage's file brings one, and the managers of the game hang models into it. What a node means is its class:

| Class | Does |
| --- | --- |
| `igGroup` | holds other nodes |
| `igTransform` | moves everything below it. It can take its matrix from an animation, for the time of the frame |
| `igSwitch` | shows some of its children |
| `igAttrSet` | sets the state for everything below it: texture, colour, blending, light |
| `igGeometry` | a mesh |
| `igLightSet`, `igLightStateSet` | lights, and which of them are on below |
| `igActor`, `igBlendMatrixSelect` | a figure with bones. Its skins (`igSkin`) are no nodes; each holds the nodes with its meshes |
| `igPlanarShadowShader`, `igProjectiveShadowShader`, `igEnvironmentMapShader2` | draw what is below them in several passes |

The game has node classes of its own for what needs a function each frame, such as `beModelCtrlNode2` for a model and `beMeterCtrlNode` for a row of digits. Each gives the traversal its own function.

## Going through it

`igFrustCullTraversal` ([source](../../src/engine/scenegraph/igFrustCullTraversal.inc)) visits the nodes from the top. It has a table with a function for each class, so a node does not know how it is drawn.

**What is out of sight is left out.** A node can have a volume around it. The box is tested against the view: outside, the node and all below it are skipped; inside, nothing below is tested any more and clipping is switched off; between the two, it goes on testing. What sticks out sideways by less than half a picture counts as inside, because the GS cuts that off by itself. Outside begins a tenth beyond the edge.

**State is a stack for each kind.** `igAttrStackManager` has a stack for every kind of attribute: one for the texture, one for the matrix, one for blending. An `igAttrSet` puts its attributes on top, visits its children and takes them off again. So the state of a mesh is whatever lies on top when it is reached, and a default where nothing does. An *override* wins over everything pushed after it.

## Sorting

Each mesh goes to `igSorter` ([source](../../src/engine/scenegraph/igSorter.inc)). It could order meshes by texture or distance. The game uses the viewer's default, which is simple:

1. the lights, then what a node has marked to come first;
2. meshes without blending, in the order of the scene;
3. meshes with blending (`igBlendStateAttr` on), also in the order of the scene, **not by distance**.

So whether two transparent things cover each other rightly depends on their order in the scene.

The result is a display list, a flat row of attributes: state, state, mesh, state, mesh. Before each mesh only the attributes that differ from the last ones written are put in.

## Sending it

`draw` calls `apply` of each attribute in the row with the `igVisualContext`. An `igTextureBindAttr` binds a texture, an `igGeometryAttr1_5` names its vertex arrays and draws. The visual context is the border: everything above it is general, and `igPsx2VisualContext` below it turns each call into one of [p2](p2-renderer.md#a-draw)'s.

A port replaces the visual context and the classes for pictures and vertices ([what touches the hardware](platform-boundary.md)), and keeps the rest.

## Where to look

| To change or watch | Look at |
| --- | --- |
| what is drawn at all | `igFrustCullTraversal::traverseTested`, the switches of the scene ([layers](layer-control.md)) |
| the order | `igSorter::addGeometry`, `igSorter::getOutput` |
| the state of a mesh | the `igAttrSet` nodes above it, or the display list before it |
| light | [lighting](p2-lighting.md) |
| the camera | [camera](camera.md) |
