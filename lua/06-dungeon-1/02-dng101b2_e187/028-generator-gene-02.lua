-- matg02.lua
-- Starts enemy group 2 when a player enters its area, unless flag 113 (set when that group is finished) is on. When
-- nobody is left in the area, no more of the group come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(113) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02")
end
