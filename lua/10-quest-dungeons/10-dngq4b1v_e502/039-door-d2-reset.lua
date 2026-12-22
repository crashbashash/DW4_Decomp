-- matt04.lua
-- When all players stand in the area, shuts doors 8 and 9 if they are open (flags 111 and 112), resets enemy group 7
-- and clears flag 106, so that this group can be fought again.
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
