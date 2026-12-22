-- matg01.lua
-- Starts enemy group 1 when a player enters its area, as long as flag 116 (group 1 finished) is not set. Once it is
-- set, the area is switched off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(116) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
end
