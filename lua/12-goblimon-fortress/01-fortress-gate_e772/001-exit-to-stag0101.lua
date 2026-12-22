-- matz00.lua
-- Exit area of the fortress gate: when all players stand in it and no scene is playing, asks whether to go to stage
-- stag0101 and takes them there, to entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70001 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stag0101", 1, mswk70001, 0)
else
end
