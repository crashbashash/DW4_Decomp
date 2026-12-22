-- matz02.lua
-- Exit to stagML11, entrance 0: when all players stand in the area and no scene is playing, the game asks whether to
-- go there.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70027 = "STCHGFONT00/font00/I<0>"
    funcStageChange("stagML11", 0, mswk70027)
else
end
