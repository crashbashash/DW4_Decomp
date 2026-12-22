-- matg07.lua
-- When a player enters the area, takes enemy group 5 away and starts group 7, unless flag 121 shows that group 7 is
-- already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    if be:FLGisOn(121) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
end
