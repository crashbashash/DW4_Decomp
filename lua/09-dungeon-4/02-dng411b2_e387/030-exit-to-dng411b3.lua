-- matz02.lua
-- Exit area to stage dng411b3: when all players stand in it and no scene is playing, it calls the stage change to
-- that stage's entrance 0.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng411b3", 0)
else
end
