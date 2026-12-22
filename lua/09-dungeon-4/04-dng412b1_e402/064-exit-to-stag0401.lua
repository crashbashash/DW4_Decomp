-- matz01.lua
-- Exit of the block: when all players stand in the area and no scene is playing, asks whether to leave for stage
-- stag0401 and goes there, to entrance 5.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70022 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stag0401", 5, mswk70022)
else
end
