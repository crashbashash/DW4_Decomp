-- matg03.lua
-- When a player enters the area, starts enemy group 3, unless flag 102 (group 3 finished) shows that it has been
-- beaten already.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(102) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03")
    else
        be:MATsetRun(0)
    end
end
