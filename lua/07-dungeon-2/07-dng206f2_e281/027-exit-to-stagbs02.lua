-- matz02.lua
-- Exit to the boss stage stagBS02: when all players stand in the area, no scene is playing and the boss gate is on,
-- the game asks whether to go there. The gate is on once flag 159 (enemy group 28 finished) is set.
g_StChangeKind = "trans"
if g_bossgate == 1 and be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70054 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stagBS02", 0, mswk70054)
else
end
