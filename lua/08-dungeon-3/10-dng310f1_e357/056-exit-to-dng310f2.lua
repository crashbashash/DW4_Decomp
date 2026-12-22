-- matz04.lua
-- Exit of final area 1 to stage dng310f2: when all players stand in the exit area and no scene is playing, starts the
-- stage change to entrance 4, without giving a question text of its own.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng310f2", 4)
else
end
