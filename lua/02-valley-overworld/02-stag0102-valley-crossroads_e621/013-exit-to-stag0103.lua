-- matg00.lua
-- Exit to stag0103, the river stage: when all players stand in the area, no scene is playing and the party holds key
-- item 2, the Boat Key, asks whether to go there; the text is that place's name. Without the Boat Key nothing
-- happens. Names with matg mostly start enemies, but this one is only an exit.
if be:SYSctlFlagFolder("IS", 2) == 1 and be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    mswk70003 = "STCHGFONT00/font00/I<13>"
    funcStageChange("stag0103", 0, mswk70003)
else
end
