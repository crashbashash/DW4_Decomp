-- matz00.lua
-- When all players stand in the exit area and no scene is playing, asks whether to go to dungeon stage dng310f1 and
-- takes them there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70038 = "STCHGFONT00/font00/I<10>"
    funcStageChange("dng310f1", 0, mswk70038, 2)
else
end
