-- matz00.lua
-- Exit from the forest grove to the dungeon stage dng308b1: when all players stand in the area and no scene is
-- playing, the game asks whether to go there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70036 = "STCHGFONT00/font00/I<20>"
    funcStageChange("dng308b1", 0, mswk70036, 3)
else
end
