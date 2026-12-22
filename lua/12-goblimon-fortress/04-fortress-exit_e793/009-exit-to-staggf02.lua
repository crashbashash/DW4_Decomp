-- matz01.lua
-- At one exit of the fortress exit stage: when all players stand in the area and no scene is playing, asks whether to
-- go to stage stagGF02, entrance 2.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70007 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stagGF02", 2, mswk70007, 1)
else
end
