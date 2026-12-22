-- matg02.lua
-- Starts enemy group 2 when a player is in its area, unless flag 150 (group 2 already finished) is on, and takes
-- group 5 away. When nobody is left in the area, no more of group 2 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    if be:FLGisOn(150) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02", 1)
end
