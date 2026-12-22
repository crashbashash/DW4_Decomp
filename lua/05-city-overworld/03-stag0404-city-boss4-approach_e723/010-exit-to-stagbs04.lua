-- matf00.lua
-- Exit to the boss stage stagBS04: when all players stand in the area and no scene is playing, asks whether to go
-- there.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70056 = "STCHGFONT00/font00/I<13>"
    funcStageChange("stagBS04", 0, mswk70056, 1)
else
end
