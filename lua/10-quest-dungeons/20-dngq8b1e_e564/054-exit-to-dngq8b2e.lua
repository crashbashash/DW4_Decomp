-- matz02.lua
-- Exit area: when all players stand in it and no scene is playing, starts the change to dngq8b2e, at entrance 0;
-- unlike the exit to stag0401 it hands over no question text.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dngq8b2e", 0)
end
