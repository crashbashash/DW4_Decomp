-- matg01.lua
-- Starts enemy group 1 when a player enters its area, as long as flag 120 (set when that group is finished) is off.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(120) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
end
