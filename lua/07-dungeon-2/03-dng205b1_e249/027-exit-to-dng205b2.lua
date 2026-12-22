-- matz02.lua
-- Exit to stage dng205b2, entrance 0: when all players stand in the area and no scene is playing, it calls the
-- stage-change helper, without giving it a question text.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng205b2", 0)
else
end
