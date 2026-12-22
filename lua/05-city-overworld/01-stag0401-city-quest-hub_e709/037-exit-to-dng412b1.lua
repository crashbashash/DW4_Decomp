-- matz01.lua
-- Exit area to the dungeon 4 stage dng412b1: when all players stand in it and no scene is playing, the game asks
-- whether to go there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70040 = "STCHGFONT00/font00/I<22>"
    funcStageChange("dng412b1", 0, mswk70040, 5)
else
end
