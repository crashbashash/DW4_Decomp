-- matz01.lua
-- Exit to block 1 of the dungeon (dng308b1): when all players stand in the area and no scene is playing, starts the
-- change of stage to entrance 1 there.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng308b1", 1)
else
end
