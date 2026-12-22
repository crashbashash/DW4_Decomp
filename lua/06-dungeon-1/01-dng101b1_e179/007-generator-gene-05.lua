-- matg05.lua
-- When a player enters the area, takes away enemy group 7 and starts group 5, unless flag 104 shows that group 5 is
-- already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    if be:FLGisOn(104) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
end
