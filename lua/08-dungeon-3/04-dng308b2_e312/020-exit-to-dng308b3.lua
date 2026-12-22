-- matz02.lua
-- Exit to block 3 of the dungeon (dng308b3): when all players stand in the area and no scene is playing, starts the
-- change of stage to entrance 0 there.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng308b3", 0)
else
end
