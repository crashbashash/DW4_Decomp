-- matg22.lua
-- Starts enemy group 22 when a player is in the area, unless flag 232 shows that the group has already been beaten.
if be:MATisPlayer() == 1 and be:FLGisOn(232) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-22")
end
