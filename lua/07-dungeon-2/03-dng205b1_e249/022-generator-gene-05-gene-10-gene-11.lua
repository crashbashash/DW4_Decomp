-- matg05.lua
-- When a player is in the area, takes away enemy groups 1, 8 and 13 to 15 and starts those of groups 5, 10, 11 and 12
-- whose flags (104, 109, 110, 111) are still off. When nobody is left in it, no more of these four come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-14")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    if be:FLGisOn(104) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
    if be:FLGisOn(109) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10", 1)
    end
    if be:FLGisOn(110) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-11", 1)
    end
    if be:FLGisOn(111) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-12", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-11", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-12", 1)
end
