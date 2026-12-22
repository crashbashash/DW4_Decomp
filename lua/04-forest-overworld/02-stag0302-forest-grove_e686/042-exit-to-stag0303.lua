-- matz01.lua
-- Exit from the forest grove to the next forest stage, stag0303: when all players stand in the area and no scene is
-- playing, the game asks whether to go there.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70019 = "STCHGFONT00/font00/I<21>"
    funcStageChange("stag0303", 0, mswk70019, 4)
else
end
