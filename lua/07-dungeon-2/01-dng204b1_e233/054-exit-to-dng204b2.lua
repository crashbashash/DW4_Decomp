-- matz02.lua
-- Exit to stage dng204b2: when all players stand in the area and no scene is playing, starts the change to that
-- stage, where they arrive at entrance 0.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng204b2", 0)
else
end
