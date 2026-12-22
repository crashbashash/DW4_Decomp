-- matz00.lua
-- Exit of the lobby shops: when all players stand in the area and no scene is playing, asks whether to go to stage
-- StagML11, at entrance 2.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70058 = "STCHGFONT00/font00/I<60>"
    funcStageChange("StagML11", 2, mswk70058, 0)
else
end
