-- matz02.lua
-- Exit to dng102b3, the next block of the dungeon: when all players stand in the area and no scene is playing, starts
-- the change to that stage at entrance 0.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng102b3", 0)
else
end
