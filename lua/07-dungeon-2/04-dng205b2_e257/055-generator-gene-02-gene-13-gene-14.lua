-- matg02.lua
-- When a player enters the area, takes away enemy groups 3, 5 and 8 and starts groups 2, 13, 14 and 15, each only
-- while its flag (134, 145, 146, 147) is off. Once nobody is in the area, those four groups make no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(134) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
    if be:FLGisOn(145) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-13", 1)
    end
    if be:FLGisOn(146) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-14", 1)
    end
    if be:FLGisOn(147) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-15", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-13", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-14", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-15", 1)
end
