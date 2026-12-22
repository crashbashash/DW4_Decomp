-- matg03.lua
-- Starts enemy groups 3, 16, 17 and 18 when a player is in the area, each only while its flag (177, 190, 191, 192)
-- does not show it finished; no more of them come once the area is empty. All four must be finished to open door 4.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(177) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03")
    end
    if be:FLGisOn(190) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-16")
    end
    if be:FLGisOn(191) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-17")
    end
    if be:FLGisOn(192) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-18")
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-16")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-17")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-18")
end
