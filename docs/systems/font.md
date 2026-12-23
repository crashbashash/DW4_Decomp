# Texts in menus and windows

`beFont` ([source](../../src/game/beFont.cpp)) puts texts into menus and windows that are part of a layer's scene. It is told what to do by [messages](../engine/messenger.md) to the group `TEXTCTL`.

A *place* for a text is an entry of the layer's `beFontInfo`. It has a name, a set, a width, an alignment, the font to use, and two switches: its panel's and its category's. A message gives name and set; the name `ALL` means every place of the set.

| Message | Does |
| --- | --- |
| `INITIALIZE` | finds the layer's node `FONT` and makes the geometry for each place. If anything is missing, the font has failed for good |
| `TEXTSET` | sets the text: a string, a number in the font's own list, or an object |
| `ALIGN` | left, right or centre, within the place's width |
| `SWITCH` | shows or hides the panel. A category hides when none of its panels shows, and appears again with the first |
| `SETPOSITION` | moves it |
| `COLOR`, `DEFAULTCOLOR`, `CANCELCOLOR` | a colour; grey 0.9; grey 0.5. Alpha stays |
| `REPLACEUNKNOWN` | puts a given character in place of those the first font does not have |

## Traps

* **An empty text shows `からっぽ`** ("empty"), and so does an object of the wrong kind. It is not a text of the game.
* **Characters can vanish.** A string is Shift-JIS and is turned into Unicode with a table of 425 characters. What is not in it is left out, without a message. A line end before the first character is left out too.
* **An unknown font name** gives the first font.
* The fonts themselves come from the file manager: each loaded file hands over the `beFontImage` objects in it.

Each character is two triangles. A place keeps its last geometry as a spare and uses the two in turn.
