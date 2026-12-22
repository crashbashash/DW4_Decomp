-- matz01.lua
-- Exit of the dungeon block: when all players stand in the area and no scene is playing, asks whether to go to stage
-- stag0301, where they arrive at entrance 3.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70017 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stag0301", 3, mswk70017)
else
end
