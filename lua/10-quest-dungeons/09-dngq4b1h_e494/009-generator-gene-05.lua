-- matg05.lua
-- When a player enters the area, takes away enemy groups 3, 4 and 7, then plays the pharaoh coffin's SQ_FIRE sequence
-- and starts enemy group 5. The group is started once per visit, and only while flag 104 (set when group 5 is
-- finished) is off.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    if be:FLGisOn(104) ~= 1 and g_gene05 ~= 1 then
        be:sd("MODELCTRL", "g_dpharocoffin", 0, "SQ_FIRE", 1)
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
        g_gene05 = 1
    end
end
