-- matz01.lua
-- Exit area of the lobby: when all players stand in it and no scene is playing, the game asks whether to go to the
-- stage StagML13.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70060 = "STCHGFONT00/font00/I<131>"
    funcStageChange("StagML13", 1, mswk70060, 1)
else
end
