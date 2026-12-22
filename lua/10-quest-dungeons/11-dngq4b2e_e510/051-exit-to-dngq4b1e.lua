-- matz01.lua
-- Exit to stage dngq4b1e, entrance 1: starts the stage change when all players stand in the area and no scene is
-- playing.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dngq4b1e", 1)
end
