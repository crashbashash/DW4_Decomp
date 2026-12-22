-- matg03.lua
-- Starts enemy group 3 when a player enters the area and stops new ones from coming when nobody is left in it. Once
-- flag 102 is on (group 3 finished), the group does not come again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(102) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-03")
end
