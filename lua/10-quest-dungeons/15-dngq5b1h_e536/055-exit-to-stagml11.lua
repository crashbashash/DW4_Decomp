-- matz02.lua
-- Exit area to stage stagML11: when all players stand in it and no scene is playing, asks whether to go there.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70027 = "STCHGFONT00/font00/I<50>"
    funcStageChange("stagML11", 0, mswk70027)
else
end
