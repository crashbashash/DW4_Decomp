-- matz00.lua
-- Exit to stag0201: when all players stand in the area and no scene is playing, asks whether to go there, arriving at
-- entrance 3.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70011 = "STCHGFONT00/font00/I<13>"
    funcStageChange("stag0201", 3, mswk70011, 0)
else
end
