-- matz02.lua
-- Exit to the next block of the dungeon: when all players stand in the area and no scene is playing, starts the
-- change to stage dng101b2.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng101b2", 0)
else
end
