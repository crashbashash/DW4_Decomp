-- start.lua
-- Runs when the stage's files are loaded. Copies the party's story flags and 12 key items into a separate set of
-- flags for the current difficulty, so each difficulty has its own record of the progress; then starts the music and
-- keeps the screen dark until first.lua. No script of this stage asks for the copies; who reads them, and why they
-- are made at character select, is not known here.
local local_0
funcStartLayerSet()
-- The party's 12 key items: 0 to 10 are the IDs and the Boat Key, 11 the offering. They go to flags 518 on for
-- normal, 530 on for hard, 542 on for very hard.
if be:SYSgetDifficulty() == 0 then
    for index = 0, 11 do
        be:FLGset(518 + index, be:SYSctlFlagFolder("IS", index))
    end
elseif be:SYSgetDifficulty() == 1 then
    for index = 0, 11 do
        be:FLGset(530 + index, be:SYSctlFlagFolder("IS", index))
    end
elseif be:SYSgetDifficulty() == 2 then
    for index = 0, 11 do
        be:FLGset(542 + index, be:SYSctlFlagFolder("IS", index))
    end
-- Developers' warning that the difficulty could not be read; the finished game shows nothing.
else
    be:MsgBox("難易度の取得に失敗しました/フラグフォルダセット中")
end
-- Story flags on normal. The copies lie at 700 to 738 and in 801, 804, 807 and 810; the last four are each the first
-- of three neighbours, one for each difficulty.
if be:SYSgetDifficulty() == 0 then
    -- Flags 1 to 6; 1 is the chapter of the lessons at the beginning. What 2 to 6 stand for is not known here.
    for index = 0, 5 do
        be:FLGset(700 + index, be:FLGisOn(1 + index))
    end
    -- Flags 19 and 20. 19 belongs to the quest dungeons; what exactly the two stand for is not known here.
    for index = 0, 1 do
        be:FLGset(706 + index, be:FLGisOn(19 + index))
    end
    -- Flags 67 to 70; 67 is Apocalymon, the first boss, defeated. What 68 to 70 stand for is not known here.
    for index = 0, 3 do
        be:FLGset(708 + index, be:FLGisOn(67 + index))
    end
    -- 83: dungeon 4 (LordKnightmon) cleared. The next one, 86: main story cleared.
    be:FLGset(712, be:FLGisOn(83))
    be:FLGset(713, be:FLGisOn(86))
    -- Flags 89 to 99; 89 is the event at the valley river. What 90 to 99 stand for is not known here.
    for index = 0, 10 do
        be:FLGset(714 + index, be:FLGisOn(89 + index))
    end
    -- 320-327 go to 725-732, 329-333 to 733-737, not 328; then 335 (Leomon's Dry Land talk), 49, 383 (his lift), 82
    -- (Seraphimon talk), 334. 321: junk shop console, 324: lobby passage 1. Rest unknown.
    for index = 0, 7 do
        be:FLGset(725 + index, be:FLGisOn(320 + index))
    end
    for index = 0, 4 do
        be:FLGset(733 + index, be:FLGisOn(329 + index))
    end
    be:FLGset(738, be:FLGisOn(335))
    be:FLGset(801, be:FLGisOn(49))
    be:FLGset(804, be:FLGisOn(383))
    be:FLGset(807, be:FLGisOn(82))
    be:FLGset(810, be:FLGisOn(334))
-- The same flags on hard. Their copies are not in one row: 7 to 12, 74 to 77 and 87 lie beside the originals, the
-- rest from 741 on. Why they are scattered is not known.
elseif be:SYSgetDifficulty() == 1 then
    for index = 0, 5 do
        be:FLGset(7 + index, be:FLGisOn(1 + index))
    end
    for index = 0, 1 do
        be:FLGset(741 + index, be:FLGisOn(19 + index))
    end
    for index = 0, 3 do
        be:FLGset(74 + index, be:FLGisOn(67 + index))
    end
    be:FLGset(743, be:FLGisOn(83))
    be:FLGset(87, be:FLGisOn(86))
    for index = 0, 10 do
        be:FLGset(744 + index, be:FLGisOn(89 + index))
    end
    for index = 0, 7 do
        be:FLGset(755 + index, be:FLGisOn(320 + index))
    end
    for index = 0, 4 do
        be:FLGset(763 + index, be:FLGisOn(329 + index))
    end
    be:FLGset(768, be:FLGisOn(335))
    be:FLGset(802, be:FLGisOn(49))
    be:FLGset(805, be:FLGisOn(383))
    be:FLGset(808, be:FLGisOn(82))
    be:FLGset(811, be:FLGisOn(334))
-- The same flags on very hard: copies in 13 to 18, 78 to 81 and 88, the rest from 771 on.
elseif be:SYSgetDifficulty() == 2 then
    for index = 0, 5 do
        be:FLGset(13 + index, be:FLGisOn(1 + index))
    end
    for index = 0, 1 do
        be:FLGset(771 + index, be:FLGisOn(19 + index))
    end
    for index = 0, 3 do
        be:FLGset(78 + index, be:FLGisOn(67 + index))
    end
    be:FLGset(773, be:FLGisOn(83))
    be:FLGset(88, be:FLGisOn(86))
    for index = 0, 10 do
        be:FLGset(774 + index, be:FLGisOn(89 + index))
    end
    for index = 0, 7 do
        be:FLGset(785 + index, be:FLGisOn(320 + index))
    end
    for index = 0, 4 do
        be:FLGset(793 + index, be:FLGisOn(329 + index))
    end
    be:FLGset(798, be:FLGisOn(335))
    be:FLGset(803, be:FLGisOn(49))
    be:FLGset(806, be:FLGisOn(383))
    be:FLGset(809, be:FLGisOn(82))
    be:FLGset(812, be:FLGisOn(334))
else
    be:MsgBox("難易度の取得に失敗しました/フラグフォルダセット中")
end
be:sd("SOUND", nil, -1, "PLAY", "RM_NSHOP")
-- The screen is dark at once; first.lua lights it up.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
