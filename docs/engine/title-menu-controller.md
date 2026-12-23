# The title menu and the options

`beNDMWTitle2` ([beNDMWTitle2.cpp](../../src/game/beNDMWTitle2.cpp)) runs the title screen, its menu and the options. The scene it runs in is described in [front-end boot](front-end-boot.md), what follows Game Start in
[load screens](load-screens.md), and how a model opens and closes in [the model controller](model-controller.md).

## The steps

| `_st0` | What happens |
| ---: | --- |
| 0 | waits until a script sends `RUN` |
| 1 | shows the logo, then "press start"; START goes on |
| 2 | Game Start or Option |
| 4 | the options; afterwards the logo again and back to 2 |
| 7 | fades out |
| 8 | sends `GENERATE_TITLE` to `LOADCTRL2` with the two settings |

The other numbers do nothing.

Every step waits until the models have finished opening or closing. **There are no times in the code**; how long something takes is decided by the sequences of the models.

"Press start" ends by itself in the same way: when the model `j_startmenu01` leaves its sequence `SQ_LINESL00`, the title fades and asks for the stage `stagIS09`, the opening movie.

## Input

A direction counts from the stick and from the buttons ([the pad](selectctrl.md#the-pad)). Where several are pressed, this order decides: up, down, then cross, then circle; in the options up, down, right, left, then the buttons.

- Only START leaves "press start".
- The menu does not wrap round. An attempt to go past an end still costs the wait for the models.
- Circle in the menu goes back to "press start". After the options, Game Start is marked again.

## Options

The three settings are language, camera and light. The game reads camera and light from the common [game data](game-ram.md), or takes 0 and 1 (near, hard) when it has just been switched on.

- The American game skips the row for the language. Two more forms are in the code, with five and seven languages, chosen by `_selLang`, which is always 0.
- **Circle does not take a change back.** It leaves the options like the last row does, and both keep the changes.
- What is shown changes at once; the settings are written when the window has closed.
- When the country has changed, the title writes the settings, stops all sound and loads the stage `stagIS08` anew. `_oldCountry` is always 1 in this version, so that does not happen.

## Reproducing the code

- The names of the cleanup functions in the exception table are part of the match: two destructors with the same bytes are not interchangeable there. This fixed the order and the scopes of the references in `updateRam`.
- Limits written as `n > k - 1` give the registers retail has; `n >= k` does not.
