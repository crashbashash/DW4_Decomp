-- matz00.lua
-- Exit of the magnet-flower stage: when all players stand in the area and no scene is playing, the game asks whether
-- to go on to stage stag0404.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70025 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stag0404", 0, mswk70025, 1)
else
end
