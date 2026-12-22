-- matg13.lua
-- When all players are in this area and flag 268 (set when enemy group 13 is finished) is off, shuts doors 5 and 6
-- and starts group 13. As soon as any player is in the area, enemy groups 10 and 11 are taken away.
if be:MATisAllPlayer() == 1 and be:FLGisOn(268) ~= 1 then
    if g_door06 ~= 1 then
        be:sd("MODELCTRL", "g_d4door", 5, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall06", 0, "ONHIT")
        g_door06 = 1
    end
    if g_door07 ~= 1 then
        be:sd("MODELCTRL", "g_d4door", 6, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall07", 0, "ONHIT")
        g_door07 = 1
    end
    be:sd("GENERATER", nil, -1, "START", "GENE-13", 1)
end
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
end
