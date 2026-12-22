-- matg04.lua
-- Starts enemy group 4 when a player enters its area, unless flag 103 shows that the group was already finished. When
-- nobody is left in the area, no more of its enemies come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(103) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-04")
end
