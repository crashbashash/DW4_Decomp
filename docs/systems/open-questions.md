# Open questions

Most questions stand at the end of the page they belong to, under "Open questions":

```sh
grep -rl "^## Open questions" docs
```

Those a player or an explorer of the game would like answered most:

| Question | Page |
| --- | --- |
| How many random numbers are drawn between the start of the game and a certain crown or drop, in ordinary play | [random numbers](rng.md) |

And without a page:

* Whether one can attack while running.

## Answered

* **A character from the end of the game may be offered no destination at the lobby's gate.** The gate goes by the [chapter](flags/flag-map.md#chapters) of the difficulty chosen: flag 2, 4, 5, 6 or 86. A difficulty not played yet has none of them and begins with the lessons.

## Searched for and not there

* **A second table of enemy values.** `beNDMWStatusInfo` objects exist in the stages and hold only names; the [database](enemy-data.md) is the only one.
* **A scan for lights in a savestate.** The [lights](../engine/p2-lighting.md#which-program-lights-a-draw) exist only while a picture is drawn.
* **Anything in `OUTER.DAT`.** It is [zeros](../engine/afs-archives.md).
