-- matt04.lua
-- When all players stand in the area, shuts doors 8 and 9 again if they are open, resets enemy group 7 and clears
-- flags 111, 112 and 106, so that the group has to be fought again to open the doors.
if be:MATisAllPlayer() == 1 then
    if be:FLGisOn(111) == 1 then
        be:sd("MODELCTRL", "g_d2door", 8, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall09", 0, "ONHIT")
        be:FLGset(111, 0)
    end
    if be:FLGisOn(112) == 1 then
        be:sd("MODELCTRL", "g_d2door", 9, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall10", 0, "ONHIT")
        be:FLGset(112, 0)
    end
    be:sd("GENERATER", nil, -1, "RESET", "GENE-07")
    be:FLGset(106, 0)
end
