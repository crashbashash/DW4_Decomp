# Viewer GUI factory

`src/engine/viewer/igViewerGuiFactory.cpp` (unit `viewer_igViewerGuiFactory`, `0x45ec90` up to `0x45f200`, MWCC `b52`
`-O4,p -sdatathreshold 2 -inline level=8,bottomup`, exceptions off) is the Alchemy viewer's `igViewerGuiFactory`: the object the scene-info
manager asks for its menu actions and widgets, and the default colours of the colour changers it holds.

| function | what it does |
| --- | --- |
| `igViewerGuiFactory_CreateAction` | a new `igViewerAction` bound to an object and the member function to call on it |
| `igViewerGuiFactory_CreateCursor` | the mouse cursor of a kind: this build has none and returns an empty reference |
| `Gap::Viewer::igViewerGuiFactory::resetFields` | the slot igObject calls after its fields are constructed or reset: gives each colour changer (menu back, menu item text, menu mark, icon back, big icon, big icon highlight, small on/off icon) its colour for every state, through `igBasicColorChanger_SetColor` or `igOnOffColorChanger_SetColor` |
| `igViewerGuiFactory_GetMeta` | slot 20: the class's metaobject |
| `igVec2f::set`, `igTextureRect::igTextureRect` | out-of-line copies of the inline setter of `igVec2f` (`dw4/maths/igMath.h`) and the inline constructor of a picture of the font texture; only the file's static initialiser calls them |
| `__sinit_igViewerGuiFactory.cpp` | constructs `elements`, the igViewerUIElements (`0x58ced0`, 692 bytes): 28 `igTextureRect` pictures, three `igVec3f`, twelve floats and ten `igVec4f` colours, in member order, then runs the constructor body that sets them |

A colour changer keeps one colour per (highlighted, on) pair and one for disabled; `SetColor` takes the two flags,
the disabled flag and the colour. The colours are members of `elements`, an `igViewerUIElements`
(`dw4/viewer/igViewerUIElements.h`), whose constructor gives them their values. The picture members, sizes and offsets
are read by no retail code.

The `igViewerUIElements` constructor is expanded into the initialiser, with its 110 inline member constructors and setters
left as calls ([build profiles](build-profiles.md), "Alchemy builds bottom-up"). The copies of the `igVec3f`
and `igVec4f` constructors and setters the linker kept are in other units: `0x19ace0`, `0x1ae1a0` and `0x1ae1b0`
in `SceneGraphLibrary`, and `0x151090` in `GfxLibrary`. The row lists them under `duplicates`.

## Evidence

The file starts after `igViewerDataPumpManager` (`0x45ec90`) and the renderer's file follows at `0x45f200`.

## Open questions

- `igViewerUIElements::MenuPos` is a descriptive name: this build has one offset where the kit's class has a menu
  offset for each axis, and nothing reads it.
