-- matg18.lua
-- When a player is in the area, takes away enemy groups 11, 14, 19 and 22 and starts group 18, unless flag 228 shows
-- that group 18 has already been beaten.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-14")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-19")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-22")
    if be:FLGisOn(228) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-18", 1)
    end
end
