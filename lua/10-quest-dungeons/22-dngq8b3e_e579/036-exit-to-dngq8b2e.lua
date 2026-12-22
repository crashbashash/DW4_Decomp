-- matz02.lua
-- Exit to the quest dungeon stage dngq8b2e, arriving at its entrance 2. It works when all players stand in the exit
-- area and no scene is playing.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dngq8b2e", 2)
end
