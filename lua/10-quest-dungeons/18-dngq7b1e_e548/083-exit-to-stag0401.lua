-- matz01.lua
-- Exit of the stage: when all players stand in the area and no scene is playing, asks whether to go to stage
-- stag0401, where they arrive at entrance 1.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70022 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stag0401", 1, mswk70022)
end
