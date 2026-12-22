-- matg04.lua
-- Starts enemy group 4 when a player is in its area, unless flag 152 (group 4 already finished) is on, and takes
-- groups 6 and 10 away. When nobody is left in the area, no more of group 4 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    if be:FLGisOn(152) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-04", 1)
end
