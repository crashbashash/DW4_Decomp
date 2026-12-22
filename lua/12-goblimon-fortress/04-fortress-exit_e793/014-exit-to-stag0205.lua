-- matz00.lua
-- At the other exit of the fortress exit stage: when all players stand in the area and no scene is playing, asks
-- whether to go to stage stag0205, entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70015 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stag0205", 1, mswk70015, 0)
else
end
