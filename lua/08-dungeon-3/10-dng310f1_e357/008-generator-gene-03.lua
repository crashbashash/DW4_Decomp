-- matg03.lua
-- Starts enemy group 3 when a player enters its area, unless flag 102 shows that the group was already finished. When
-- nobody is left in the area, no more of its enemies come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(102) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-03")
end
