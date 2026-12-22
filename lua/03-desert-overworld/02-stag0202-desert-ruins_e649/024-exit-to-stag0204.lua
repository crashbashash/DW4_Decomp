-- matz02.lua
-- Exit to stag0204: when all players stand in the area and no scene is playing, asks whether to go there, arriving at
-- entrance 0.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70014 = "STCHGFONT00/font00/I<15>"
    funcStageChange("stag0204", 0, mswk70014, 3)
else
end
