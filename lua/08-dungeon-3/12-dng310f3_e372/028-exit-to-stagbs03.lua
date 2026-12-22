-- matz06.lua
-- Exit through the boss gate: when all players stand in the area, no scene is playing and the gate has power (enemy
-- groups 10 and 11 finished), asks whether to go to the boss stage stagBS03.
g_StChangeKind = "trans"
if g_bossgate == 1 and be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70055 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stagBS03", 0, mswk70055)
else
end
