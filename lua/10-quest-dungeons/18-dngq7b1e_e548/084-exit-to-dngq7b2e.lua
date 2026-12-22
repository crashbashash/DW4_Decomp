-- matz02.lua
-- Exit to the quest dungeon's stage dngq7b2e: when all players stand in the area and no scene is playing, calls the
-- stage change to its entrance 0.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dngq7b2e", 0)
end
