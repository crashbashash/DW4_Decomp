-- matz02.lua
-- Exit area of the fortress hub: when all players stand in it and no scene is playing, asks whether to go to stage
-- stagGF04.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70009 = "STCHGFONT00/font00/I<11>"
    funcStageChange("stagGF04", 1, mswk70009, 2)
else
end
