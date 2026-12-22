-- matz02.lua
-- Exit to the dungeon's next block, dng307b2: when all players stand in the area and no scene is playing, starts the
-- change to its entrance 0, with no question text given.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng307b2", 0)
else
end
