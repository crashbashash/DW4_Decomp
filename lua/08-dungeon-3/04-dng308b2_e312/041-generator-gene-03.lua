-- matg03.lua
-- Starts enemy group 3 when a player enters its area, unless flag 118 (group 3 finished) is set, and takes away group
-- 5. When nobody is left in the area, no more of group 3 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    if be:FLGisOn(118) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-03", 1)
end
