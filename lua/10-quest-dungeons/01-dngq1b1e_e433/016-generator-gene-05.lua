-- matg05.lua
-- Starts enemy group 5 when a player enters the area, unless flag 104 shows that the group is already finished. When
-- the area is left, no more enemies of the group come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(104) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05")
end
