-- matz01.lua
-- Exit back to dng102b1, the block before this one: when all players stand in the area and no scene is playing,
-- starts the change to that stage at entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng102b1", 1)
else
end
