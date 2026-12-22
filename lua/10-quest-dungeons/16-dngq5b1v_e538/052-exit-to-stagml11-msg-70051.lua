-- matz03.lua
-- Exit area: when all players stand in it and no scene is playing, asks whether to go to the stage stagML11 and takes
-- them to its entrance 0.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70051 = "STCHGFONT00/font00/I<50>"
    funcStageChange("stagML11", 0, mswk70051)
else
end
