-- matz03.lua
-- Exit area to stage dng310f2: when all players stand in it and no scene is playing, starts the stage change that
-- brings them in at entrance 10.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng310f2", 10)
else
end
