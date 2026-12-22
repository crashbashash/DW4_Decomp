-- matg05.lua
-- Starts enemy group 5 when a player is in the area, as long as flag 104 (group 5 finished) is off. When nobody is
-- left in the area, no more enemies of the group come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(104) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05")
end
