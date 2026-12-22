-- matz00.lua
-- Exit to the dungeon stage dng102b1: when all players stand in the area and no scene is playing, asks whether to go
-- there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70030 = "STCHGFONT00/font00/I<16>"
    funcStageChange("dng102b1", 0, mswk70030, 1)
else
end
