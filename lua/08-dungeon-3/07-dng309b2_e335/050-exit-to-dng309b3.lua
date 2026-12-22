-- matz02.lua
-- Exit to stage dng309b3: when all players stand in the area and no scene is playing, calls the stage-change helper
-- for entrance 0 there.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng309b3", 0)
else
end
