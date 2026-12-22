-- matz03.lua
-- Exit area to the quest dungeon stage dngq3b1e: when all players stand in it and no scene is playing, the game asks
-- whether to go there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70043 = "STCHGFONT00/font00/I<24>"
    funcStageChange("dngq3b1e", 0, mswk70043, 8)
else
end
