-- matg08.lua
-- When a player enters the area, starts enemy group 11, unless flag 110 (group 11 finished) is on. When nobody is
-- left in the area, no more of them come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(110) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-11")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-11")
end
