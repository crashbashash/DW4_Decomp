-- matg08.lua
-- Starts enemy group 8 when a player is in its area, unless flag 156 (group 8 already finished) is on, and takes
-- group 9 away. When nobody is left in the area, no more of group 8 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    if be:FLGisOn(156) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-08", 1)
end
