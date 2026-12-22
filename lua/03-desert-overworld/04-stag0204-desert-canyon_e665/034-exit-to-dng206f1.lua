-- matz01.lua
-- Exit of the desert canyon: when all players stand in the area and no scene is playing, asks whether to go to
-- dng206f1, arriving at entrance 0.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70034 = "STCHGFONT00/font00/I<10>"
    funcStageChange("dng206f1", 0, mswk70034, 1)
else
end
