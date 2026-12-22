-- matz07.lua
-- Exit area to the quest dungeon stage dngq7b1e: when all players stand in it and no scene is playing, the game asks
-- whether to go there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70047 = "STCHGFONT00/font00/I<28>"
    funcStageChange("dngq7b1e", 0, mswk70047, 1)
else
end
