-- matz02.lua
-- Exit through the boss gate: when the gate is on, all players stand in the area and no scene is playing, the game
-- asks whether to go to the boss stage stagBS01.
g_StChangeKind = "trans"
if g_bossgate == 1 and be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70053 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stagBS01", 0, mswk70053)
else
end
