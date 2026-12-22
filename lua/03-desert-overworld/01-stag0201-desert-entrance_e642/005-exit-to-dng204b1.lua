-- matz01.lua
-- Exit to dungeon 2: when all players stand in the area and no scene is playing, asks whether to go to dng204b1.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70032 = "STCHGFONT00/font00/I<18>"
    funcStageChange("dng204b1", 0, mswk70032, 1)
else
end
