-- matz00.lua
-- At an exit of the forest entrance: when all players stand in the area and no scene is playing, asks whether to go
-- into the dungeon stage dng307b1.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70035 = "STCHGFONT00/font00/I<17>"
    funcStageChange("dng307b1", 0, mswk70035, 5)
else
end
