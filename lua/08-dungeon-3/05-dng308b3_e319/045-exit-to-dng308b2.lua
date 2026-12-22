-- matz01.lua
-- Exit to the dungeon's stage dng308b2, arriving at entrance 1: starts the stage change when all players stand in the
-- area and no scene is playing.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng308b2", 1)
else
end
