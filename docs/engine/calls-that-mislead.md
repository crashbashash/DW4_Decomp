# Calls that do something else than they seem to

In C++ a call does not always show which way it takes. A left-out argument has a default, functions of one name are told apart by the types of their arguments, and a value may change its type on the way.
Whoever writes the game anew in another language, with this source beside him, meets here the places where the call alone leads to the wrong way. Places where the shorter call does what one expects are not listed.

## Default arguments

| The call | What the default does | Where |
| --- | --- | --- |
| `igConvertString(text, vector)` | The default is a format, `" < %f , %f , %f > "`, and the text is read with `sscanf`. The numbers need `<` before them and commas between them; blanks do no harm, and the `>` may be missing. A text that breaks off leaves the numbers read so far in the vector. `igConvertStringToArray`, which takes any brackets or none, runs only when 0 is given as the format, and no caller does that | [igUtils](../../src/engine/datapump/igUtils.inc); the `V<...>` of the scripts' messages, `Lua_sd_OptionalArg` in [be.cpp](../../src/game/be.cpp) |
| `probe->appendRay(ray)` | Only front sides count (`igRay::FRONT_SIDE`): a triangle the ray meets from behind does not stop it. The walls and floors of a stage are tested this way, the mouse in the menus and in the viewer with `BOTH_SIDES` | `beHitLandModel::traceOrder` in [beHitLandModel.cpp](../../src/game/beHitLandModel.cpp), `igIntersect::intersectRay` in [igIntersect.inc](../../src/engine/maths/igIntersect.inc) |
| `colour.packColor()` | `RGBA` means red in the lowest byte and alpha in the highest, `0xAABBGGRR` as a number. Each part is held between 0 and 1 first | [igVec4f.inc](../../src/engine/maths/igVec4f.inc) |
| `sorter->beginCompoundRenderPackage(transparent)` | The package is drawn in its usual place; with `true` as the second argument it goes ahead of the opaque ones. Inside a package that is already open both arguments are ignored: the outer call has decided | [igSorter.inc](../../src/engine/scenegraph/igSorter.inc) |
| `stack->pushLightState(light)` | The light is an ordinary state, which one further down in the scene replaces. With `true`, as the viewer gives it for the lights of its own list, it is an override: nothing pushed after it takes its place | `igViewerRenderer::pushLightStates` in [igViewerRenderer.cpp](../../src/engine/viewer/igViewerRenderer.cpp) |
| `igGetRegistryValue(registry, section, name, value)` | A number or truth value that is missing or cannot be read becomes 0 or `false`, so the old content of `value` is lost. A vector has no default argument, and where the setting is missing the one given is not stored: the vector stays as it was | [igUtils](../../src/engine/datapump/igUtils.inc), [igRegistry.inc](../../src/engine/core/igRegistry.inc) |
| `driverDatabase->load()` | An empty name means `drivers.ini`, looked for as it is, then in Alchemy's folder, then in the program's | [igDriverDatabase.inc](../../src/engine/core/igDriverDatabase.inc) |

## One name, several functions

| The calls | What decides, and what happens | Where |
| --- | --- | --- |
| `be:sd(group, name, number, message, x)` and `be:DMsetSD` in the scripts | A text as `x` is the arguments, and the message goes at once. A number is a delay in frames, and the message has no arguments. `nil` counts as a text: at once, without arguments. With six values the fifth is the arguments and the sixth the delay | [be.cpp](../../src/game/be.cpp), `sd_29` to `sd_32`; `igLuaGlue::Method::findMethod` in [igLuaGlue.cpp](../../src/engine/lua/igLuaGlue.cpp) |
| every function of `be` | Elsewhere Lua turns the text `"30"` into the number 30 and back where one is needed; these functions do not. A value of the wrong kind is reported as an error, and the function runs with 0 in its place. One that has several forms is not run at all, since none fits | `igLuaGlue::Type::matchType` and `igLuaGlue::Value::Value` in [igLuaGlue.cpp](../../src/engine/lua/igLuaGlue.cpp) |
| `MDLsetWorldPosTarget` | three numbers, or one text `V<x,y,z>`. This text is read with a format of its own, which has the `V` in it | [be.cpp](../../src/game/be.cpp) |
| `node->setFlags(flags)`, `node->setFlags(flags, on)` | The first replaces all flags. The second only switches the given ones on or off | [igNode.h](../../include/dw4/scenegraph/igNode.h) |
| `mask->setBit(n)`, `mask->setAll()`, and both with a truth value behind | With `false` they clear | [igBitMask.h](../../include/dw4/core/igBitMask.h) |
| `context->setClearColor(vector)`, `setClearColor(number)`, `getClearColor()`, `getClearColor(vector)` | The PS2 has 128 for opaque. Both ways to set halve the alpha; the vector's parts are not limited, so one above 1 runs over into the next. Asked for as a number the alpha comes back doubled, as it was given. Asked for as a vector it stays halved, 0.5 for opaque; only `igDOFShader` asks this way | [buffer.inc](../../src/engine/gfx/psx2/buffer.inc) |
| `context->setTextureSource(handle, x)` | An `igImage *` is a picture to convert and load. A `void *` is the bare pixels of a movie's frame, and is refused for any other kind of texture | [texture.inc](../../src/engine/gfx/psx2/texture.inc) |
| `matrixStack->push()`, `push(matrix)` | Without a matrix it copies the top one. On an empty stack it does nothing | [igMatrixStack.h](../../include/dw4/datapump/igMatrixStack.h) |
| `stack->popAttr(x)`, `fastPopAttr(x)` | `x` only says which stack: that of its kind and unit. What lies on top goes, whether it is `x` or not | [igAttrStackManager.h](../../include/dw4/scenegraph/igAttrStackManager.h) |
| `path->configure(x)` | A list of nodes or another path replaces the path. A single node is added at its end | [igGraphPath.inc](../../src/engine/scenegraph/igGraphPath.inc) |
| `combiner->add(...)` with four arguments, and with eleven | The short one takes the animation's own priority and leaves the blend to the combiner: where no transition is described for the two animations, a third of the new one's length. The long one blends as its last four arguments say. The game starts its motions with the long one. The short one it uses once, for a new model's first animation, with `kOverride` and `kNone`, and then nothing is blended | `beAction2::startMotionSet` and `onMessageText` in [beAction2.cpp](../../src/game/beAction2.cpp), [igAnimationCombiner.inc](../../src/engine/scenegraph/igAnimationCombiner.inc) |
| `sequence->getMatrix(...)` | With a whole number first it gives the matrix of that key; with a matrix first, the one at a time in nanoseconds, between two keys | [igTransformSequence.h](../../include/dw4/scenegraph/igTransformSequence.h) |

## The class that really answers

- **Creating an object may give another class.** `igVertexArray::_instantiateRefFromPool` returns an `igPsx2VertexArray1_1`, `igGeometryAttr` an `igGeometryAttr1_5`, `igFile` an `igMediaFile`. The class description
  names the one to make (`_abstractProxy`, [objects and metadata](objects-and-metadata.md)). So a virtual call on such an object goes to the derived class, though the source beside it names only the base.
- **Attributes call the PS2's context directly.** `APPLY_TO_VC` ([igAttrApply.h](../../include/dw4/attrs/igAttrApply.h)) casts the `igVisualContext *` to `igPsx2VisualContext` and goes past the virtual table. A class
  derived from it with functions of its own would not be asked by the attributes.
- **One class can change its virtual table.** `igTextureBindAttr::setFastApply` puts `applyFast` in the place of `apply`; it then binds a texture without loading it first. The setting
  `enableIgTextureAttrFastApply` turns this on, and it is off unless the settings say otherwise ([igTextureBindAttr.inc](../../src/engine/attrs/igTextureBindAttr.inc)).
- **`igSwitch::removeChild` stands beside `igGroup`'s and is not virtual.** Called through an `igGroup *`, the group's own runs: the child goes, and the mask of visible children keeps its old length. The game's
  layers call the right one. A child that is added, either way, is hidden until it is switched on ([igSwitch.inc](../../src/engine/scenegraph/igSwitch.inc), [igBitMask.inc](../../src/engine/scenegraph/igBitMask.inc)).

## Values that change their type

| Where | What happens |
| --- | --- |
| Truth values handed to scripts, [be.cpp](../../src/game/be.cpp) | They arrive as the numbers 1 and 0, and in Lua 4 [0 is true](script-engine-lua.md#the-language). `if be:FLGisOn(n) then` therefore always goes on; the scripts compare with `== 1`. Two forget it, [026](../../lua/08-dungeon-3/06-dng309b1_e327/026-door-d3-flag-111.lua) and [054](../../lua/08-dungeon-3/06-dng309b1_e327/054-flag-126-set.lua) of stage `dng309b1`. 21 more test `MDLisCallName("WPos")` this way, where the engine calls with no other word |
| Numbers from scripts, `igLuaGlue::Value::Value` | Lua counts in `double`. For a parameter that is a whole number the fraction is cut off, toward zero: `be:MDLaddHp(be:MDLgetMHp() / 2)` adds 50 for 101 |
| Numbers in a message's text, `Lua_sd_OptionalArg` | `I<...>` and `L<...>` are read digit by digit up to the `>`, and nothing checks that they are digits. `I<1.5>` gives 85 |
| Positions as text, `MDLgetPosStr` and its like in [be.cpp](../../src/game/be.cpp) | They are written with `%f`, six places behind the point, and read back from there. The result need not be the same float |
| Meters, `beMeterCtrl::updateRam` in [beMeterCtrl.cpp](../../src/game/beMeterCtrl.cpp); MP in [beNDMWMdlPlayer.cpp](../../src/game/beNDMWMdlPlayer.cpp) and [beNDMWPanelWaza.cpp](../../src/game/beNDMWPanelWaza.cpp) | `value * 100 / maximum` is divided as whole numbers and only then becomes a float, so these bars know whole per cents. A meter tied to a model's HP (`SETMODELHP`) is empty below 1 %, while the model still lives. A player's HP bar is worked out in floats and shows at least one unit |
| The end of an animation, `beAction2::updateWaitCheck` in [beAction2.cpp](../../src/game/beAction2.cpp) | `duration <= state->_localTime` compares a number without sign with one that has it, and C++ takes both without sign. A negative local time is thus past the end |
| `igStringRef` from a `const char *`, [igStringRef.h](../../include/dw4/core/igStringRef.h) | The text is entered in the table of [interned strings](lists-and-strings.md#interned-strings), without a word in the source. From then on `==` compares addresses, which for two `igStringRef` means equal texts, capitals included. `<` compares addresses as well: a list kept with `sortedAdd` is not in alphabetical order |
| `char`, in the letters of `igFont::getTriangleCount(const char *)`, [igFont.inc](../../src/engine/gui/igFont.inc) | It has a sign. A byte from 0x80 on reaches the font as 0xFF80 and up. The game's own [beFont.cpp](../../src/game/beFont.cpp) takes the sign away before it puts the two bytes of a Japanese letter together |
| `asBool`, `asInt` in [igStringObj.inc](../../src/engine/core/igStringObj.inc) | A setting is true or false by its first letter, `t` or `f`; `1` and `on` cannot be read and give the default. The command line is the other way: only `on` and `true` are true, everything else is false (`igCommandLine::getDefaultValue`). A whole number is read with `%i`: a leading 0 makes it octal, `0x` hexadecimal |

Told on pages of their own: how [time becomes a float](model-actions.md#the-clocks), how the PS2 [rounds and overflows](model-actions.md#floating-point-is-not-host-floating-point), whole numbers in the
[damage](../systems/combat-damage.md), and the [order of a matrix product](matrix-primitives.md).

## Open questions

- Whether the local time of an animation is ever negative when its end is tested.
- Whether a byte from 0x80 on ever reaches the font through the `const char *` form, and whether a font has letters with such numbers.
