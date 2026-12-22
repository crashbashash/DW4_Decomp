-- matz00.lua
-- Exit of the lobby: when all players stand in the area and no scene is playing, asks whether to go to stage StagML12
-- and takes them there.
g_StChangeKind = "run"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70059 = "STCHGFONT00/font00/I<91>"
    funcStageChange("StagML12", 0, mswk70059, 0)
else
end
