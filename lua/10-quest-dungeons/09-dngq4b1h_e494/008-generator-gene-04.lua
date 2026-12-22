-- matg04.lua
-- Starts enemy group 4 when a player enters the area and stops it making more enemies when nobody is left inside.
-- Once flag 103 is on (set when group 4 is finished), the group no longer comes.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(103) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-04")
end
