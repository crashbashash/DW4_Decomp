-- matg12.lua
-- Starts enemy group 12 when a player is in the area, as long as flag 111 (group 12 finished) is off. When nobody is
-- left in the area, no more enemies of the group come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(111) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-12")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-12")
end
