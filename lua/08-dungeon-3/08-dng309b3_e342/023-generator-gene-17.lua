-- matg17.lua
-- When a player enters or leaves the area and somebody is in it, takes away enemy group 5 and starts group 17, unless
-- flag 173 shows that group 17 was already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    if be:FLGisOn(173) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-17", 1)
    end
end
