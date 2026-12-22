-- matz02.lua
-- Exit to the stage stagML11: when all players stand in the area and no scene is playing, asks whether to go there
-- and starts the change to its entrance 0.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70027 = "STCHGFONT00/font00/I<14>"
    funcStageChange("stagML11", 0, mswk70027)
else
end
