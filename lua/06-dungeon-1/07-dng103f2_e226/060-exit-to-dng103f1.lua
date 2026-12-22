-- matz01.lua
-- Exit area back to the stage dng103f1: when all players stand in it and no scene is playing, it starts the change to
-- that stage's entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng103f1", 1)
else
end
