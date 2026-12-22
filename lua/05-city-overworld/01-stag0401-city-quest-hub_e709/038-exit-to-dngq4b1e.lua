-- matz02.lua
-- Exit area to quest dungeon 4: when all players stand in it and no scene is playing, the game asks whether to go
-- there. The difficulty decides which of three versions is loaded: dngq4b1e, dngq4b1h or dngq4b1v.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70044 = "STCHGFONT00/font00/I<23>"
    if be:SYSgetDifficulty() == 0 then
        funcStageChange("dngq4b1e", 0, mswk70044, 9)
    elseif be:SYSgetDifficulty() == 1 then
        funcStageChange("dngq4b1h", 0, mswk70044, 9)
    else
        funcStageChange("dngq4b1v", 0, mswk70044, 9)
    end
else
end
