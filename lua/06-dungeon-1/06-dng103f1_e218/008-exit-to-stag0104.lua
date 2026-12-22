-- matz01.lua
-- Exit to stag0104: when all players stand in the area and no scene is playing, asks whether to go there and, if so,
-- takes them to its entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70004 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stag0104", 1, mswk70004)
else
end
