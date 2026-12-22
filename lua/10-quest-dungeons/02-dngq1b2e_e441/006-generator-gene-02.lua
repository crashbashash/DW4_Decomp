-- matg02.lua
-- Starts enemy group 2 when a player enters the area, unless flag 111 shows that the group was already beaten. When
-- nobody is left in the area, no more of its enemies come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(111) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02")
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02")
end
