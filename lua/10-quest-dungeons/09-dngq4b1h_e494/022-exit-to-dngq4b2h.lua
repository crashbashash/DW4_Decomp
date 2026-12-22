-- matz01.lua
-- Exit to the next part of the dungeon: when all players stand in the area and no scene is playing, starts the change
-- to stage dngq4b2h, entrance 0.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dngq4b2h", 0)
end
