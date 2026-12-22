-- matz01.lua
-- Exit of the dungeon block to stage stag0202, entrance 1: when all players stand in the area and no scene is
-- playing, the game asks whether to go there.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70012 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stag0202", 1, mswk70012)
else
end
