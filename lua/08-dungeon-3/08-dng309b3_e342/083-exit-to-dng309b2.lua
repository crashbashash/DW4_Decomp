-- matz01.lua
-- Exit to dng309b2, the neighbouring block of the dungeon: when all players stand in the area and no scene is
-- playing, starts the change to that stage, at entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng309b2", 1)
else
end
