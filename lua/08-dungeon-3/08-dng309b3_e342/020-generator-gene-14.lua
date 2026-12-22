-- matg14.lua
-- Starts enemy group 14 when a player is in the area, unless flag 170 shows that the group was already finished.
if be:MATisPlayer() == 1 and be:FLGisOn(170) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-14")
end
