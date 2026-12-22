-- matz01.lua
-- Exit to dng412b3, another block of the same dungeon: when all players stand in the area and no scene is playing,
-- starts the change to that stage at entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng412b3", 1)
else
end
