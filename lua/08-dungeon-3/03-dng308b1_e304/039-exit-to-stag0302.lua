-- matz01.lua
-- Exit of the dungeon block: when all players stand in the area and no scene is playing, asks whether to go to stage
-- stag0302, at entrance 3.
mswk70018 = "STCHGFONT00/font00/I<10>"
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    funcStageChange("stag0302", 3, mswk70018)
else
end
