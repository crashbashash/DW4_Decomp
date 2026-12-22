-- matz02.lua
-- Exit area: when all players stand in it and no scene is playing, starts the change to stage dngq8b2e, arriving at
-- entrance 2.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dngq8b2e", 2)
end
