-- matz06.lua
-- Exit area to dng310f3: when all players stand in it and no scene is playing, starts the change to that stage, where
-- they arrive at entrance 3.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng310f3", 3)
else
end
