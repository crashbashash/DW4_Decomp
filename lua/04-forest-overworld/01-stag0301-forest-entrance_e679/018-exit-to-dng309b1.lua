-- matz01.lua
-- At an exit of the forest entrance: when all players stand in the area and no scene is playing, asks whether to go
-- into the dungeon stage dng309b1.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70037 = "STCHGFONT00/font00/I<18>"
    funcStageChange("dng309b1", 0, mswk70037, 3)
else
end
