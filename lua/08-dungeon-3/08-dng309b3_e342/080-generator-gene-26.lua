-- matg26.lua
-- When a player enters the area, takes away enemy groups 20 and 22 and starts group 26, unless flag 182 shows that it
-- is already finished. When nobody is left in the area, group 26 makes no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-20")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-22")
    if be:FLGisOn(182) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-26", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-26", 1)
end
