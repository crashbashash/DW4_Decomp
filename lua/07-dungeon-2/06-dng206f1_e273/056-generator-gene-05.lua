-- matg05.lua
-- Starts enemy group 5 when a player enters the area, and lets no more come once nobody is in it. If flag 104 (set
-- when group 5 is finished) is on, the area is switched off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(104) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05")
end
