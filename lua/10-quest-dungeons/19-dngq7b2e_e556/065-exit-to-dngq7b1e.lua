-- matz01.lua
-- Exit to the quest dungeon stage dngq7b1e, arriving at its entrance 1, when all players stand in the area and no
-- scene is playing.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dngq7b1e", 1)
end
