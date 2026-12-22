-- matg05.lua
-- When a player enters the area, takes away enemy groups 1, 4, 6 and 10 and starts those of groups 7, 12, 13 and 14
-- that are not finished (flags 106, 111, 112, 113). When nobody is left in it, no more of these four come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    if be:FLGisOn(106) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
    if be:FLGisOn(111) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-12", 1)
    end
    if be:FLGisOn(112) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-13", 1)
    end
    if be:FLGisOn(113) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-14", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-12", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-13", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-14", 1)
end
