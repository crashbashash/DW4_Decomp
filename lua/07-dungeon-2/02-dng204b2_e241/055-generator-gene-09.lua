-- matg09.lua
-- When a player is in the area, starts enemy group 9. If flag 136 shows that the group was already finished, calls
-- MATsetRun(0) for the area instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(136) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09")
    else
        be:MATsetRun(0)
    end
end
