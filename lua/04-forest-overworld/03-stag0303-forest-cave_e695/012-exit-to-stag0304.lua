-- matg00.lua
-- Exit to stag0304: when all players stand in the area and no scene is playing, asks whether to go there and, if so,
-- changes the stage.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70020 = "STCHGFONT00/font00/I<9>"
    funcStageChange("stag0304", 0, mswk70020, 1)
else
end
