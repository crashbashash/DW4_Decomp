-- matz02.lua
-- Exit to dng412b4, the next block of the dungeon: when all players stand in this area and no scene is playing,
-- starts the stage change to that stage's entrance 0.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng412b4", 0)
else
end
