-- matz00.lua
-- Exit to stag0202, the next part of the desert: when all players stand in the area and no scene is playing, asks
-- whether to go there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70013 = "STCHGFONT00/font00/I<17>"
    funcStageChange("stag0202", 0, mswk70013, 3)
else
end
