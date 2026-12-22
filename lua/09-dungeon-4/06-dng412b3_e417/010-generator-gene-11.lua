-- matg11.lua
-- When a player is in the area, takes away enemy group 15 and starts group 11, unless flag 110 (group 11 finished) is
-- on. When nobody is left in the area, no more enemies of group 11 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    if be:FLGisOn(110) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-11", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-11", 1)
end
