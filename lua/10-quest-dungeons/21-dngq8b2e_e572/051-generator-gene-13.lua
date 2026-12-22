-- matg12.lua
-- When a player enters the area, takes enemy group 15 away and starts group 13, unless flag 156 shows that it is
-- already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    if be:FLGisOn(156) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-13", 1)
    end
end
