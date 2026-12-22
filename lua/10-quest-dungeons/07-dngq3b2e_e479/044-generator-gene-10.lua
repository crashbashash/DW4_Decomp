-- matg08.lua
-- Starts enemy group 10 when a player enters the area, unless flag 131 shows that the group was already finished.
if be:MATisPlayer() == 1 and be:FLGisOn(131) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-10")
end
