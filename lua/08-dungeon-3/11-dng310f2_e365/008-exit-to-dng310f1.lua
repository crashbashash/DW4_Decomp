-- matz07.lua
-- Exit area to dng310f1: when all players stand in it and no scene is playing, starts the change to that stage, where
-- they arrive at entrance 7.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng310f1", 7)
else
end
