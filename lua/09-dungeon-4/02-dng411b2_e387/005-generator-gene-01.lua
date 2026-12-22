-- matg01.lua
-- Starts enemy group 1 when a player enters the area and stops it making more when the area is empty. Once flag 117
-- is set (group 1 finished, door 0 open), the area switches itself off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(117) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01")
end
