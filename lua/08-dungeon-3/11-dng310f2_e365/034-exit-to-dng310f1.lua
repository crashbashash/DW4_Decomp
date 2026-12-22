-- matz01.lua
-- Exit to dng310f1: when all players stand in the area and no scene is playing, starts the stage change to entrance 4
-- there, without a question text.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng310f1", 4)
else
end
