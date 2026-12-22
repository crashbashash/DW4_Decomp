-- mats00.lua
-- Exit area to stage stagML11: when all players stand in it and no scene is playing, the game asks whether to go
-- there.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70027 = "STCHGFONT00/font00/I<20>"
    funcStageChange("stagML11", 0, mswk70027, 3)
else
end
