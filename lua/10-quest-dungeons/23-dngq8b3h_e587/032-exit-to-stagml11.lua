-- matz03.lua
-- Exit area: when all players stand in it and no scene is playing, asks whether to leave for stage stagML11 and goes
-- to its entrance 0.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70027 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stagML11", 0, mswk70027)
else
end
