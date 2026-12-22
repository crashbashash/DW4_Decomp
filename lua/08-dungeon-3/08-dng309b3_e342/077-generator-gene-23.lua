-- matg23.lua
-- When a player is in the area, stops enemy groups 15 and 16 and takes their living enemies away, then starts group
-- 23 unless flag 179 (set when group 23 is finished) is on.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-16")
    if be:FLGisOn(179) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-23", 1)
    end
end
