-- matz01.lua
-- Exit to the stage stag0301: when all players stand in the area and no scene is playing, asks whether to go there
-- and takes them to its entrance 5.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70017 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stag0301", 5, mswk70017)
else
end
