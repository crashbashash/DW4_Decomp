-- matg02.lua
-- Starts enemy group 2 when a player enters the area and stops new ones from coming when nobody is left in it. Once
-- flag 101 is on (group 2 finished), the group does not come again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(101) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02")
end
