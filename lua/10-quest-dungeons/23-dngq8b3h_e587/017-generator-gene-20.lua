-- matg20.lua
-- When a player enters the area, takes away enemy group 18 and starts group 20, unless flag 206 shows that group 20
-- was already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-18")
    if be:FLGisOn(206) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-20", 1)
    end
end
