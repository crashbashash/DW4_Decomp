-- matg21.lua
-- When a player enters the area, takes away enemy group 19 and starts group 21, unless flag 207 shows that group 21
-- was already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-19")
    if be:FLGisOn(207) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-21", 1)
    end
end
