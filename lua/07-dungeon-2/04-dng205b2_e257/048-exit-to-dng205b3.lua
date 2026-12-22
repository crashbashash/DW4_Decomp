-- matz02.lua
-- Exit to stage dng205b3, entrance 0: starts the stage change when all players stand in the area and no scene is
-- playing.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng205b3", 0)
else
end
