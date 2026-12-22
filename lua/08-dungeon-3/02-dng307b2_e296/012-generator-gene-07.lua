-- matg07.lua
-- Starts enemy group 7 when a player enters its area, unless flag 120 (group already beaten) is set, and takes groups
-- 3 and 5 away. When nobody is left in the area, no more of group 7 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    if be:FLGisOn(120) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07", 1)
end
