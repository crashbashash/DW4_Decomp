-- matg01.lua
-- Starts enemy group 1 when a player enters its area, unless flag 100 shows that the group was already finished. When
-- nobody is left in the area, no more of its enemies come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(100) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01")
end
