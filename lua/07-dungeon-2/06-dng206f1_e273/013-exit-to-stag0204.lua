-- matz01.lua
-- Exit of the dungeon area: when all players stand in it and no scene is playing, asks whether to go to stage
-- stag0204, arriving at entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70014 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stag0204", 1, mswk70014)
else
end
