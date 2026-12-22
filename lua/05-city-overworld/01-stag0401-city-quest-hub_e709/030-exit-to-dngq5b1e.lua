-- matz09.lua
-- Exit area to quest dungeon 5: when all players stand in it and no scene is playing, the game asks whether to go
-- there. The difficulty decides which of three versions is loaded: dngq5b1e, dngq5b1h or dngq5b1v.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70045 = "STCHGFONT00/font00/I<30>"
    if be:SYSgetDifficulty() == 0 then
        funcStageChange("dngq5b1e", 0, mswk70045, 10)
    elseif be:SYSgetDifficulty() == 1 then
        funcStageChange("dngq5b1h", 0, mswk70045, 10)
    else
        funcStageChange("dngq5b1v", 0, mswk70045, 10)
    end
else
end
