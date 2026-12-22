-- matg16.lua
-- When a player is in the area, takes away enemy groups 10 and 14 and starts group 16, unless flag 115 (group 16
-- finished) is on. When nobody is left in the area, no more enemies of group 16 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-14")
    if be:FLGisOn(115) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-16", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-16", 1)
end
