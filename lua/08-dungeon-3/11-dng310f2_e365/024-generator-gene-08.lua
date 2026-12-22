-- matg08.lua
-- Starts enemy group 8 when a player enters the area, unless flag 138 (set when group 8 is finished) is on. Once
-- nobody is in the area, the group sends no more enemies.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(138) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-08")
end
