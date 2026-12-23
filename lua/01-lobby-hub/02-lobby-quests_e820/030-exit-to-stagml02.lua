-- mate01.lua
-- Exit of the lobby to the Commander Room (stage stagML02): when all players stand in the area, asks whether to go
-- there. Closed while flag 424 (quest act in progress) is on; start.lua then also switches the device g_cytrerp2 off.
if be:FLGisOn(424) == 0 then
    -- How the party leaves, for the helpers in func.lua; other exits use 'run' or 'stay'. What 'trans' looks like is
    -- not shown here.
    g_StChangeKind = "trans"
    if be:MATisAllPlayer() == 1 then
        -- Takes away the names of floor points and their signs, so that they do not stand beside the question.
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font00/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font01/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font02/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font03/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font04/CLR", 5)
        be:DMsetSD("MODELCTRL", "i_stpnl06", -1, "SQ_CLOSE")
        be:DMsetSD("MODELCTRL", "i_pointcur", -1, "SQ_CLOSE")
        mswk70028 = "STCHGFONT00/font00/I<59>"
        -- Entrance 0 is the usual one. What the last value, 0, does is not known; other exits pass 2.
        funcStageChange("stagML02", 0, mswk70028, 0)
    end
else
end
