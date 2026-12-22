-- matz01.lua
-- Exit area of the lobby shops: when all players stand in it and no scene is playing, asks whether to go to stage
-- StagML12, arriving at its entrance 1.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70059 = "STCHGFONT00/font00/I<61>"
    funcStageChange("StagML12", 1, mswk70059, 1)
else
end
