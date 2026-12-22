-- matg01.lua
-- When a player enters or leaves the area and somebody is in it, starts enemy group 1, unless flag 100 shows that the
-- group has already been finished.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(100) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
end
