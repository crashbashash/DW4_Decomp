-- matz01.lua
-- Exit area of the fortress gate: when all players stand in it and no scene is playing, asks whether to go on to
-- stage stagGF02 and takes them there, to entrance 0.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70007 = "STCHGFONT00/font00/I<10>"
    funcStageChange("stagGF02", 0, mswk70007, 1)
else
end
