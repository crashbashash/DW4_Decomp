-- matf00.lua
-- Exit area: when all players stand in it and no scene is playing, asks whether to go to stage stag0301 and takes
-- them there.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70017 = "STCHGFONT00/font00/I<19>"
    funcStageChange("stag0301", 1, mswk70017, 0)
else
end
