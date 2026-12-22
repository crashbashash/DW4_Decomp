-- matg01.lua
-- Starts enemy group 1 when a player enters the area and stops new ones from coming when nobody is left in it. Once
-- flag 100 is on (group 1 finished, door 0 open), the group does not come again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(100) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01")
end
