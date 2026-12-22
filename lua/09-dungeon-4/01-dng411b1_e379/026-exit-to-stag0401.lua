-- matz01.lua
-- Exit of the area: when all players stand in it and no scene is playing, asks whether to leave the dungeon for the
-- stage stag0401, where they arrive at entrance 4.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70022 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stag0401", 4, mswk70022)
else
end
