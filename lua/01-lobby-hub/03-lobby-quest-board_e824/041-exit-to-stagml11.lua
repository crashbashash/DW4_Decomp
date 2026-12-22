-- matz00.lua
-- Exit area of the lobby: when all players stand in it and no scene is playing, the game asks whether to go to the
-- stage StagML11.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70058 = "STCHGFONT00/font00/I<144>"
    funcStageChange("StagML11", 1, mswk70058, 0)
else
end
