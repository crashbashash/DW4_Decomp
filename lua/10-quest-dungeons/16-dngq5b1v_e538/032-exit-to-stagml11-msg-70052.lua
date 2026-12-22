-- matz04.lua
-- Exit area: when all players stand in it and no scene is playing, the game asks whether to leave for stage stagML11.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70052 = "STCHGFONT00/font00/I<50>"
    funcStageChange("stagML11", 0, mswk70052)
else
end
