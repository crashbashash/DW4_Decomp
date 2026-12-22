-- matz03.lua
-- Second exit to the quest's third stage, at entrance 1: when all players stand in the area and no scene is playing,
-- starts the change to the version of that stage for the current difficulty (dngq8b3e, dngq8b3h or dngq8b3v).
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    if be:SYSgetDifficulty() == 0 then
        funcStageChange("dngq8b3e", 1)
    elseif be:SYSgetDifficulty() == 1 then
        funcStageChange("dngq8b3h", 1)
    elseif be:SYSgetDifficulty() == 2 then
        funcStageChange("dngq8b3v", 1)
    end
end
