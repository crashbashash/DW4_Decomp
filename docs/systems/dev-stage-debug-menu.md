# The developers' stage: reaching any stage

`stag0000` is a test stage left on the disc: a grid as a floor, nothing around it, and people who change the game when talked to. No door leads there; its name stands in one script. It loads like any other stage.

The scripts are in [01-stage-select-list](../../lua/14-misc/01-stage-select-list_e603) (entry 603).

**In a normal game only one of the people is there**, the Digi-elf who leads to any stage, and the two rocks. The others are left out while flag 960 is set ([script](../../lua/14-misc/01-stage-select-list_e603/047-layer-setup-sq-hide.lua)), and every new save has it set (`beNDMWGameRam::resetPlayer`). Set the byte `0x6e0` of [both copies of the
save](save-format.md) to 0 to meet them all.

## Who is there

| Who | Does |
| --- | --- |
| Digi-elf 1 | sets the size of texts to normal or smallest |
| Digi-elf 2 | **goes to any stage** |
| Digi-elf 3 | sets the difficulty to hard or very hard |
| Digi-elf 4 | `TIME00` to `TIME06` and `フィールドクエスト` (field quest): sets the [story's flags and key items](flags/flag-map.md) as they are at the start of a chapter |
| Digi-elf 5 | gives one [form](digivolution-and-sidequests.md) or all |
| Digi-elf 6 | gives the experience for level 16, 36, 46, 50, 76, 100, 106, 200 or 999. The level follows with the next enemy hit |
| two Goburimon | are there to be hit for that |
| Leomon | ends it and leads to the Main Lobby, `stagML11` |
| two rocks | give nine of every disk, and 9,999,999 bits |

## Going to a stage

Digi-elf 2 shows nine pages. The first line of a page is `つぎのページ`, the next page; the stages follow:

| Page | Stages | Script |
| ---: | --- | --- |
| 1 | stag0001, stag0101, stag0102, stag0103, stag0104, stag0201, stag0202, stag0203, stag0204, stag0205, stag0301 | 048 |
| 2 | stag0302, stag0303, stag0304, stag0401, stag0403, stag0404, stagBS01, stagBS02, stagBS03, stagBS04, stagBS05 | 049 |
| 3 | stagBS06, stagGF01, stagGF02, stagGF03, stagGF04, stagIS07, stagIS08, stagIS09, stagIS10, stagIS11, stagIS12 | 050 |
| 4 | stagIS13, stagIS20, stagML02, stagML11, stagML12, stagML13, stagML14, dng101b1, dng101b2, dng102b1, dng102b2 | 065 |
| 5 | dng102b3, dng103f1, dng103f2, dng204b1, dng204b2, dng205b1, dng205b2, dng205b3, dng206f1, dng206f2, dng307b1 | 066 |
| 6 | dng307b2, dng308b1, dng308b2, dng308b3, dng309b1, dng309b2, dng309b3, dng309b4, dng310f1, dng310f2, dng310f3 | 067 |
| 7 | dng411b1, dng411b2, dng411b3, dng412b1, dng412b2, dng412b3, dng412b4, dngq1b1e, dngq1b2e, dngq2b1e, dngq2b2e | 068 |
| 8 | dngq2b2h, dngq3b1e, dngq3b2e, dngq4b1e, dngq4b1h, dngq4b1v, dngq4b2e, dngq4b2h, dngq4b2v, dngq5b1e, dngq5b1h | 069 |
| 9 | dngq5b1v, dngq6b01, dngq7b1e, dngq7b2e, dngq8b1e, dngq8b2e, dngq8b3e, dngq8b3h, dngq8b3v | 070 |

A stage is entered at its first entrance.

**From a script.** `STAGECTL NEXTSTAGE <stage>` changes the stage, and `PLAYERPOINT SETGENERATEPOS I<n>` beforehand picks the entrance: 0 is the usual one, 3 the way back into the Main Lobby. The scripts send both with the same delay, then take the layers and the players' control away. The number behind the name in
`DMsetSD` is the time to send it.

**In a running game's memory.** The lobby's gate menu has a prepared message for each open destination, with the stage's name in it. Pointing one at another name before it is chosen works for most. Two ways do not work: changing the text of a name, since the same text names the stage's files, and changing the
message once it is under way, since the old stage is gone by then and the new one never finishes. One crash is not explained: the message for Death Valley pointed at `dng101b1`, a stage the menu above enters without trouble.

An arena entered this way has its boss, which comes from the arena's own scripts, and the gate back appears after the fight.

## Open questions

* Which texts the size changes.
