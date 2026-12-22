-- matz01.lua
-- Exit back to the quest's first stage (dngq8b1e), at entrance 1: starts the stage change when all players stand in
-- the area and no scene is playing.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dngq8b1e", 1)
end
