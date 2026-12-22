-- mate00.lua
-- When all players stand in this area, sets flag 336 and, if no scene is playing, asks whether to go to the
-- neighbouring lobby stage stagML12, at entrance 5.
g_StChangeKind = "trans"
if be:MATisAllPlayer() == 1 then
    if be:FLGisOn(336) == 0 then
        be:FLGset(336, 1)
    end
    if be:DMgetCount() == 0 then
        mswk70049 = "STCHGFONT00/font00/I<47>"
        funcStageChange("stagML12", 5, mswk70049, 2)
    end
end
