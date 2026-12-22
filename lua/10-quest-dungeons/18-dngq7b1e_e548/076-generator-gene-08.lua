-- matg07.lua
-- Starts enemy group 8 when a player enters the area, unless flag 107 (group 8 finished) is set. When nobody is in
-- the area any more, no more enemies of the group come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(107) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-08")
end
