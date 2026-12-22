-- matg11.lua
-- When a player enters the area, takes enemy group 15 away and starts group 12, unless flag 155 shows that it is
-- already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    if be:FLGisOn(155) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-12", 1)
    end
end
