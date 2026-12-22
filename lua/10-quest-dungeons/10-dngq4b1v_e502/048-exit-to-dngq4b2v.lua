-- matz01.lua
-- Exit to the next stage of the quest, dngq4b2v: when all players stand in the area and no scene is playing, starts
-- the stage change.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dngq4b2v", 0)
end
