-- matg04.lua
-- When a player enters the area, starts enemy group 5, unless flag 104 (group 5 finished) shows that it has been
-- beaten already.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(104) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05")
    else
        be:MATsetRun(0)
    end
end
