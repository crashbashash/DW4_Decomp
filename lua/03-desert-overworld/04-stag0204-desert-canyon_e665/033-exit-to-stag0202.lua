-- matz00.lua
-- Exit of the desert canyon: when all players stand in the area and no scene is playing, asks whether to go to stage
-- stag0202, arriving at entrance 3.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70012 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stag0202", 3, mswk70012, 0)
else
end
