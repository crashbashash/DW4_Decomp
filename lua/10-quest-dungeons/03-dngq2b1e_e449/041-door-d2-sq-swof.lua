-- matg01.lua
-- Takes away enemy group 9 when a player enters the area; once all players are in, shuts doors 0 and 1 and starts
-- group 1. When flag 100 (set when group 1 is finished) is on, starts group 2 instead, unless flag 101 (group 2
-- finished) is on.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    if be:FLGisOn(100) ~= 1 then
        if be:MATisAllPlayer() == 1 and g_gene01 ~= 1 then
            be:sd("MODELCTRL", "g_d2door", 0, "SQ_SWOF")
            be:sd("HITLANDMODEL", "doorwall01", 0, "ONHIT")
            be:sd("MODELCTRL", "g_d2door", 1, "SQ_SWOF")
            be:sd("HITLANDMODEL", "doorwall02", 0, "ONHIT")
            be:sd("GENERATER", nil, -1, "START", "GENE-01", 1)
            g_gene01 = 1
        end
    elseif be:FLGisOn(101) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02", 1)
end
