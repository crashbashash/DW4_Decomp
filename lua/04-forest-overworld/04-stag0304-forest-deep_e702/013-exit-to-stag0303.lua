-- mate00.lua
-- When all players stand in the exit area and no scene is playing, asks whether to go to stage stag0303 and takes
-- them there.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70019 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stag0303", 1, mswk70019, 0)
else
end
