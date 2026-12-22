-- matz01.lua
-- Exit to Goblin Fortress: when all players stand in the area and no scene is playing, asks whether to go to
-- stagGF01.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70006 = "STCHGFONT00/font00/I<33>"
    funcStageChange("stagGF01", 0, mswk70006, 1)
else
end
