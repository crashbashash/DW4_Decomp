-- matg07.lua
-- When a player is in the area, starts enemy group 7. If flag 134 shows that the group was already finished, calls
-- MATsetRun(0) for the area instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(134) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07")
    else
        be:MATsetRun(0)
    end
end
