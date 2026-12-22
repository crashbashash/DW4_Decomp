-- matg01.lua
-- Starts enemy group 1 when a player enters the area. Once flag 120 (set when group 1 is finished) is on, the group
-- does not come again and the area is switched off.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(120) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
end
