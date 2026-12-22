-- matz01.lua
-- Exit of the dungeon's first block: when all players stand in the area and no scene is playing, asks whether to go
-- to stage stag0101, the valley entrance, and takes them there.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70001 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stag0101", 2, mswk70001)
else
end
