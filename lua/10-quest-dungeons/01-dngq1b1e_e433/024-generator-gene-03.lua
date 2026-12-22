-- matg03.lua
-- Starts enemy group 3 when a player enters the area, unless flag 102 shows that the group is already finished.
-- Leaving the area does not stop the group.
if be:MATisPlayer() == 1 and be:FLGisOn(102) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-03")
end
