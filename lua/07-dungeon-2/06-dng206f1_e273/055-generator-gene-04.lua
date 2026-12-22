-- matg04.lua
-- Starts enemy group 4 when a player enters the area, and lets no more come once nobody is in it. If flag 103 (set
-- when group 4 is finished) is on, the area is switched off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(103) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-04")
end
