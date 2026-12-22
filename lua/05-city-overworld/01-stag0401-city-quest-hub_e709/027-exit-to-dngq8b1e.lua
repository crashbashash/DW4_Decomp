-- matz06.lua
-- Exit area to the quest dungeon stage dngq8b1e: when all players stand in it and no scene is playing, the game asks
-- whether to go there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70048 = "STCHGFONT00/font00/I<27>"
    funcStageChange("dngq8b1e", 0, mswk70048, 2)
else
end
