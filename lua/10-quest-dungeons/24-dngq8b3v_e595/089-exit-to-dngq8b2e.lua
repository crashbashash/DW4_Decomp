-- matz01.lua
-- Exit to the stage dngq8b2e, arriving at its entrance 1. It works when all players stand in the exit area and no
-- scene is playing.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dngq8b2e", 1)
end
