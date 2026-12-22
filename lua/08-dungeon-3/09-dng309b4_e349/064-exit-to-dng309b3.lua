-- matz01.lua
-- Exit to the neighbouring dungeon stage dng309b3: when all players stand in the area and no scene is playing, starts
-- the change of stage to its entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng309b3", 1)
else
end
