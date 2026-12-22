-- matg26.lua
-- When a player is in the area, takes away enemy group 24 and starts group 26, unless flag 125 (group 26 finished) is
-- on. When nobody is left in the area, no more enemies of group 26 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-24")
    if be:FLGisOn(125) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-26", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-26", 1)
end
