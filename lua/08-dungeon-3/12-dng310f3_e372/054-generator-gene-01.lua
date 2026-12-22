-- matg01.lua
-- Starts enemy group 1 when a player is in its area, unless flag 149 (group 1 already finished) is on, and takes
-- group 5 away. When nobody is left in the area, no more of group 1 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    if be:FLGisOn(149) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01", 1)
end
