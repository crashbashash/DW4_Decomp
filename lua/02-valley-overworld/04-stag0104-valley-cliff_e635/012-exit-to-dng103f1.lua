-- matz00.lua
-- Exit to the dungeon stage dng103f1: when all players stand in the area and no scene is playing, the game asks
-- whether to go there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70031 = "STCHGFONT00/font00/I<13>"
    funcStageChange("dng103f1", 0, mswk70031, 1)
else
end
