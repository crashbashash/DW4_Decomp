-- matz02.lua
-- Exit to stage dng308b2: when all players stand in the area and no scene is playing, starts the change to that stage
-- at its entrance 0.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng308b2", 0)
else
end
