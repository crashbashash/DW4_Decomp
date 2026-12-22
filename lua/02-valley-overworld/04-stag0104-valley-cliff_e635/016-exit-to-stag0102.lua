-- matz01.lua
-- Exit to the valley stage stag0102: when all players stand in the area and no scene is playing, the game asks
-- whether to go there.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70002 = "STCHGFONT00/font00/I<14>"
    funcStageChange("stag0102", 4, mswk70002, 0)
else
end
