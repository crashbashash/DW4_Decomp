-- matz00.lua
-- Exit to dungeon 1: when all players stand in the area and no scene is playing, asks whether to go to dng101b1.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70029 = "STCHGFONT00/font00/I<32>"
    funcStageChange("dng101b1", 0, mswk70029, 2)
else
end
