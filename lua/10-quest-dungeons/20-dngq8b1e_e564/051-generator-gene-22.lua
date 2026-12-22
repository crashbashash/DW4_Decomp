-- matg22.lua
-- When a player is in the area, takes away enemy groups 12 and 19 and starts group 22, unless flag 121 shows that
-- group 22 is already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-19")
    if be:FLGisOn(121) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-22", 1)
    end
end
