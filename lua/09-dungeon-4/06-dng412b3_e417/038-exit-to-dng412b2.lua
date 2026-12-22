-- matz01.lua
-- Exit to dng412b2: when all players stand in this area and no scene is playing, starts the stage change to that
-- stage's entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng412b2", 1)
else
end
