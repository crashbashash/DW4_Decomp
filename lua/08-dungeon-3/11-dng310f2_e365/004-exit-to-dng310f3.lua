-- matz03.lua
-- Exit area to dng310f3: when all players stand in it and no scene is playing, starts the change to that stage, where
-- they arrive at entrance 4.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng310f3", 4)
else
end
