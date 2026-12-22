-- matz00.lua
-- Exit of Leomon's stage: when all players stand in the area and no scene is playing, asks whether to go back to
-- stage stagGF02.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70007 = "STCHGFONT00/font00/I<21>"
    funcStageChange("stagGF02", 1, mswk70007, 0)
else
end
