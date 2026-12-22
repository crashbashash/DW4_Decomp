-- matg08.lua
-- When a player enters the area, starts enemy groups 10, 16, 17 and 18, each only while its own flag (142, 148, 149,
-- 150: group finished) is off. When the area is left, these groups make no more enemies.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(142) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10")
    end
    if be:FLGisOn(148) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-16")
    end
    if be:FLGisOn(149) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-17")
    end
    if be:FLGisOn(150) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-18")
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-16")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-17")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-18")
end
