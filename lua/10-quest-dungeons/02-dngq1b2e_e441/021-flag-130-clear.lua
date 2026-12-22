if be:MATisPlayer() == 0 and be:FLGisOn(130) == 1 and (be:FLGisOn(133) == 0 or be:FLGisOn(134) == 0) then
    be:sd("MODELCTRL", "g_dwbutton1", 0, "SQ_SWOF")
    be:FLGset(130, 0)
end
