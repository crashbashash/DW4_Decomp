# What is left of Alchemy's viewer

What is left of Alchemy's viewer in the game, beside the [frame loop](engine-boot.md#the-loop).

## The scene-info manager

`igViewerSceneInfoManager` ([source](../../src/engine/viewer/igViewerSceneInfoManager.cpp)) takes each scene of a stage's file, puts its graph into the viewer's scene, and takes its cameras, its length and its up direction. Every frame it moves
the scene's time and tells the view.

`_operationMode` chooses who moves the camera: 0 picking, 1 rotating, 2 flying, 3 rotating in the manner of Maya, and from `_firstCameraMode` on the scene's cameras. The game sets its own mode, `beCameraMode` ([camera](camera.md)).

Everything the viewer shows is a field of `igViewerParameters`. Whoever changes a field tells which one it was, and `igViewerSceneInfoManagerController` passes it to the renderer or the manager.

The hot keys of a development build are still bound: `F` fits the view, `D` prints the view matrix, `C` looks at the marked object, `H` changes what the interface shows, `R` leaves the mode, two mouse buttons play and pause. The others are empty.

## Settings and interface

- `igViewerDefaults` holds the options of the settings file's section `INSIGHT`. All viewer objects share one copy, counted by its users.
- `igViewerGuiFactory` ([source](../../src/engine/viewer/igViewerGuiFactory.cpp)) makes the interface's parts and gives them their colours. A part has a colour for each pair of marked and on, and one for switched off. This build has no mouse pointer. The
  positions of 28 pictures of the interface are set at the start and read by nothing.

## Open questions

- The names of the handlers that do nothing come from the key they are bound to.
