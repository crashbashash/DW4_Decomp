-- matg09.lua
-- Starts enemy group 9 when a player enters the area and stops more from coming when nobody is in it. Once flag 174
-- is on (set when group 9 is finished), the group is not started again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(174) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-09")
end
