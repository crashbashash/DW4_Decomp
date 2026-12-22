-- matg01.lua
-- When a player enters the area, starts enemy group 1; if flag 100 says that it is already finished, switches the
-- area's script off instead. When nobody is left in the area, no more enemies of the group come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(100) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01")
end
