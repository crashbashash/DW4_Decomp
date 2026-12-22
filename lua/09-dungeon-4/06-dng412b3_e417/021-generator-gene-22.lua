-- matg22.lua
-- When a player is in the area, takes away enemy group 20 and starts group 22, unless flag 121 (group 22 finished) is
-- on. When nobody is left in the area, no more enemies of group 22 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-20")
    if be:FLGisOn(121) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-22", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-22", 1)
end
