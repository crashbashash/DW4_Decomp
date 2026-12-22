-- matg04.lua
-- Starts enemy group 4 when a player is in the area, unless flag 142 shows that the group was already finished.
if be:MATisPlayer() == 1 and be:FLGisOn(142) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-04")
end
