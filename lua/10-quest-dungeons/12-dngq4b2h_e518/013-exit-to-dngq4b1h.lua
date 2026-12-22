-- matz01.lua
-- Exit to the stage dngq4b1h, arriving at its entrance 1; works when all players stand in the area and no scene is
-- playing.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dngq4b1h", 1)
end
