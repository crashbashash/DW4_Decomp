-- matz02.lua
-- Exit to the neighbouring valley stage stag0102: when all players stand in the area and no scene is playing, asks
-- whether to go there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70002 = "STCHGFONT00/font00/I<34>"
    funcStageChange("stag0102", 0, mswk70002, 4)
else
end
