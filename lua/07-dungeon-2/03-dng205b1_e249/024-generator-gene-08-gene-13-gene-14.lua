-- matg07.lua
-- When a player is in the area, takes away enemy groups 1, 5 and 10 to 12 and starts those of groups 8, 13, 14 and 15
-- whose flags (107, 112, 113, 114) are still off. When nobody is left in it, no more of these four come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    if be:FLGisOn(107) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08", 1)
    end
    if be:FLGisOn(112) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-13", 1)
    end
    if be:FLGisOn(113) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-14", 1)
    end
    if be:FLGisOn(114) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-15", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-08", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-13", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-14", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-15", 1)
end
