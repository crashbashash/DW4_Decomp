-- matz05.lua
-- Exit area to the quest dungeon stage dngq1b1e: when all players stand in it and no scene is playing, the game asks
-- whether to go there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70041 = "STCHGFONT00/font00/I<26>"
    funcStageChange("dngq1b1e", 0, mswk70041, 6)
else
end
