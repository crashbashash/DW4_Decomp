-- matg05.lua
-- Starts enemy group 5 when a player is in its area, unless flag 153 (group 5 already finished) is on, and takes
-- groups 1 and 2 away. When nobody is left in the area, no more of group 5 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    if be:FLGisOn(153) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05", 1)
end
