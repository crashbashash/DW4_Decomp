-- matz01.lua
-- Exit to the next stage of the quest, dngq4b2e: when all players stand in the area and no scene is playing, starts
-- the change to its entrance 0.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dngq4b2e", 0)
end
