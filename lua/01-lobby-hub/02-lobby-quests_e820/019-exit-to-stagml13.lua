-- matz01.lua
-- Exit of the lobby: when all players stand in the area and no scene is playing, asks whether to go to stage StagML13
-- and takes them there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70060 = "STCHGFONT00/font00/I<92>"
    funcStageChange("StagML13", 0, mswk70060, 2)
else
end
