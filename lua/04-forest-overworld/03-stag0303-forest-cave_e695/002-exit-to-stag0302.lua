-- matz00.lua
-- Exit to stag0302: when all players stand in the area and no scene is playing, asks whether to go there and, if so,
-- changes the stage.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70018 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stag0302", 4, mswk70018, 0)
else
end
