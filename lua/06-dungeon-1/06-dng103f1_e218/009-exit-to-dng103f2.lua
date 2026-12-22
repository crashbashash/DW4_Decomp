-- matz02.lua
-- Exit to dng103f2, the next stage of the dungeon: when all players stand in the area and no scene is playing, starts
-- the change to that stage at its entrance 0.
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    g_StChangeKind = "stay"
    funcStageChange("dng103f2", 0)
else
end
