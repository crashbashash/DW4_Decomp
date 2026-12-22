-- matz01.lua
-- Exit to the dungeon stage dng205b1: when all players stand in the area and no scene is playing, asks whether to go
-- there, arriving at entrance 0.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70033 = "STCHGFONT00/font00/I<14>"
    funcStageChange("dng205b1", 0, mswk70033, 1)
else
end
