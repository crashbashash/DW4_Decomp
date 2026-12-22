-- matg17.lua
-- When a player is in the area, takes away enemy groups 12, 13, 20 and 21 and starts group 17, unless flag 227 shows
-- that group 17 has already been beaten.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-20")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-21")
    if be:FLGisOn(227) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-17", 1)
    end
end
