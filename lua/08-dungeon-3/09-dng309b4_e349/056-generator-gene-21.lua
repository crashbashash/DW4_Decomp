-- matg21.lua
-- Starts enemy group 21 when a player is in the area, unless flag 231 shows that the group has already been beaten.
if be:MATisPlayer() == 1 and be:FLGisOn(231) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-21")
end
