-- matg05.lua
-- Starts enemy group 6 when a player enters the area and stops new ones from coming when nobody is in it. Once flag
-- 105 (set when group 6 is finished) is on, the group does not come again and the area is switched off.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(105) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-06")
end
