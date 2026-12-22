-- matg07.lua
-- When a player enters the area, starts enemy group 10, unless flag 109 (group 10 finished) shows that it has been
-- beaten already.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(109) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10")
    else
        be:MATsetRun(0)
    end
end
