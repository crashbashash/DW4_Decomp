-- matg11.lua
-- When a player enters or leaves the area and somebody is in it, takes enemy group 6 away and starts group 11, unless
-- flag 110 shows that group 11 is already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(110) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-11", 1)
    end
end
