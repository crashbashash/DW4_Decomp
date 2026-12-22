-- matz01.lua
-- Exit back to stag0101: when all players stand in the area and no scene is playing, asks whether to go there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70001 = "STCHGFONT00/font00/I<17>"
    funcStageChange("stag0101", 4, mswk70001, 0)
else
end
