-- matz01.lua
-- Exit of the dungeon's entrance block: when all players stand in the area and no scene is playing, asks whether to
-- go to stage stag0201, where they arrive at entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70011 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stag0201", 1, mswk70011)
else
end
