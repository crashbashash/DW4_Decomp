-- matg02.lua
-- Starts enemy group 2 when a player enters the area, unless flag 121 (group 2 finished) is set, and takes the
-- enemies of group 6 away. When nobody is left in the area, group 2 makes no more.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(121) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02", 1)
end
