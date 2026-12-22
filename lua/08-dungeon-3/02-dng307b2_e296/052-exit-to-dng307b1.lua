-- matz01.lua
-- Exit to the stage dng307b1: when all players stand in the area and no scene is playing, calls the stage-change
-- helper for entrance 1 there, without a question text.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng307b1", 1)
else
end
