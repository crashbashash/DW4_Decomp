-- matg18.lua
-- When a player is in the area, takes away enemy groups 20 and 21 and starts group 18, unless flag 117 (group 18
-- finished) is on. When nobody is left in the area, no more enemies of group 18 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-20")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-21")
    if be:FLGisOn(117) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-18", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-18", 1)
end
