-- matg12.lua
-- When a player is in this area, takes enemy group 8 away and starts group 12, unless flag 267 shows that group 12 is
-- already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(267) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-12", 1)
    end
end
