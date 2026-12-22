-- matz02.lua
-- Exit of the area: when all players stand in it and no scene is playing, takes them to block 2 of the dungeon
-- (dng411b2), without a question text.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("dng411b2", 0)
else
end
