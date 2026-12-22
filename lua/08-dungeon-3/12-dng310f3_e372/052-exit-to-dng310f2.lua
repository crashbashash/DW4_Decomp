-- matz02.lua
-- Exit area to stage dng310f2: when all players stand in it and no scene is playing, starts the change to that stage
-- at its entrance 11.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng310f2", 11)
else
end
