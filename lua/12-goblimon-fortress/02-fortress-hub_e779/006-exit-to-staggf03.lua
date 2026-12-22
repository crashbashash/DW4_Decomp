-- matz01.lua
-- Exit area of the fortress hub: when all players stand in it and no scene is playing, asks whether to go to stage
-- stagGF03.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70008 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stagGF03", 0, mswk70008, 1)
else
end
