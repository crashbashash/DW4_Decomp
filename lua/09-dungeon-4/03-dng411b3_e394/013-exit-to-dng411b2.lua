-- matz01.lua
-- Exit to the stage dng411b2, at its entrance 1: runs the stage change when all players stand in the area and no
-- scene is playing.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng411b2", 1)
else
end
