-- matg05.lua
-- When a player is in the area, takes away enemy group 8 and starts group 5, unless flag 215 shows that group 5 is
-- already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(215) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
end
