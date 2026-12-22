-- matg11.lua
-- When a player enters the area, takes away enemy groups 1, 5 and 11 and starts group 12 (while flag 111 is off) and
-- group 13 (while flag 112 is off and g_matg12 is 1). When nobody is left in it, groups 12 and 13 make no more
-- enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    if be:FLGisOn(111) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-12", 1)
    end
    if be:FLGisOn(112) ~= 1 and g_matg12 == 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-13", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-12", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-13", 1)
end
