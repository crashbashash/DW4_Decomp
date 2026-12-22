-- matz01.lua
-- Exit to the neighbouring dungeon stage dng101b1, at its entrance 1: starts the stage change when all players stand
-- in the area and no scene is playing.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng101b1", 1)
else
end
