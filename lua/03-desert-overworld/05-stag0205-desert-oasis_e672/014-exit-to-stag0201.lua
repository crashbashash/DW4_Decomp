-- mate00.lua
-- Exit to stage stag0201: when all players stand in the area and no scene is playing, asks whether to go there.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70011 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stag0201", 0, mswk70011, 2)
else
end
