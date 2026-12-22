-- matg05.lua
-- When a player enters the area, takes away enemy groups 3, 4 and 7, living enemies included. Unless flag 104 (group
-- 5 finished) is set, it also sets off the pharaoh's coffin and starts enemy group 5, once per visit.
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
