-- matg00.lua
-- Exit to stag0103: when all players stand in the area, no scene is playing and entry 2 of the flag folder is held,
-- asks whether to go there.
if be:SYSctlFlagFolder("IS", 2) == 1 and be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70003 = "STCHGFONT00/font00/I<13>"
    funcStageChange("stag0103", 0, mswk70003)
else
end
