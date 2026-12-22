-- matg05.lua
-- When a player is in the area, takes enemy groups 3 and 10 away and starts enemy group 5, unless flag 132 shows that
-- group 5 was already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    if be:FLGisOn(132) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
end
