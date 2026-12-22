-- matg12.lua
-- Starts enemy group 12 when a player enters the area, and stops it when nobody is left there. Once flag 142 (set
-- when group 12 is finished) is on, it starts nothing and calls MATsetRun(0) instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(142) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-12")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-12")
end
