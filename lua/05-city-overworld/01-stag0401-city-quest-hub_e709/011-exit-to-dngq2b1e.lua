-- matz04.lua
-- Exit area to the quest dungeon stage dngq2b1e: when all players stand in it and no scene is playing, the game asks
-- whether to go there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70042 = "STCHGFONT00/font00/I<25>"
    funcStageChange("dngq2b1e", 0, mswk70042, 7)
else
end
