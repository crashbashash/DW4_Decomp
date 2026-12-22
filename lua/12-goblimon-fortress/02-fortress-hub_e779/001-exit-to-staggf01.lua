-- matz00.lua
-- Exit area of the fortress hub: when all players stand in it and no scene is playing, asks whether to go to stage
-- stagGF01.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70006 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stagGF01", 1, mswk70006, 0)
else
end
