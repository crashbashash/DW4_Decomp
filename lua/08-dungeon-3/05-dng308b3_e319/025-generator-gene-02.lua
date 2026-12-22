-- matg02.lua
-- Starts enemy group 2 when a player enters its area, unless flag 140 shows that the group was already beaten, and
-- takes groups 5 and 9 away.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    if be:FLGisOn(140) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
end
