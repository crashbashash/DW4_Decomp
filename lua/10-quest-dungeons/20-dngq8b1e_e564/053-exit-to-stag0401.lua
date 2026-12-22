-- matz01.lua
-- Exit area: when all players stand in it and no scene is playing, asks whether to leave this quest stage for stage
-- stag0401 and goes there, at entrance 2.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70022 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stag0401", 2, mswk70022)
end
