-- matg07.lua
-- Starts enemy group 7 when a player enters the area, unless flag 137 (set when group 7 is finished) is on. Once
-- nobody is in the area, the group sends no more enemies.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(137) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07")
end
