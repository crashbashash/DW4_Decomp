-- matg01.lua
-- Starts enemy group 1 when a player enters the area, and stops new enemies when nobody is in it. Once flag 100
-- (group 1 finished) is set, the group no longer comes.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(100) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01")
end
