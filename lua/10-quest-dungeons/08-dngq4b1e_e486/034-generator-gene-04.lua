-- matg04.lua
-- Starts enemy group 4 when a player enters the area and stops new ones from coming when nobody is left in it. Once
-- flag 103 is on (group 4 finished), the group does not come again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(103) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-04")
end
