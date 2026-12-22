-- matg18.lua
-- When a player is in the area, takes enemy groups 10 and 12 away and starts group 17, unless flag 143 (group 17
-- finished) is set.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    if be:FLGisOn(143) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-17", 1)
    end
end
