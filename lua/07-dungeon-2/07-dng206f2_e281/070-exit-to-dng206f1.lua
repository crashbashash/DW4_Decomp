-- matz01.lua
-- Exit back to the previous area, dng206f1: when all players stand in it and no scene is playing, starts the stage
-- change to that area's entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng206f1", 1)
else
end
