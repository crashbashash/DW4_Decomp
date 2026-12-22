-- mate00.lua
-- At an exit of the forest entrance: when all players stand in the area and no scene is playing, asks whether to go
-- on to the forest stage stag0302.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70018 = "STCHGFONT00/font00/I<16>"
    funcStageChange("stag0302", 0, mswk70018, 1)
else
end
