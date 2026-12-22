-- matz00.lua
-- Exit to the Goblimon fortress (stagGF04): when all players stand in the area and no scene is playing, asks whether
-- to go there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70009 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stagGF04", 0, mswk70009, 1)
else
end
