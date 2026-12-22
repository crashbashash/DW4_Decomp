-- matz01.lua
-- Exit to the dungeon stage dng102b2: when all players stand in the area and no scene is playing, starts the change
-- to that stage, at its entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng102b2", 1)
else
end
