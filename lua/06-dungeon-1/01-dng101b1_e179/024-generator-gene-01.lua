-- matg01.lua
-- When a player enters the area, starts enemy group 1; if flag 100 shows that the group is already finished, switches
-- the area's script off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(100) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
end
