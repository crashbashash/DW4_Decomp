-- matg06.lua
-- Starts enemy group 6 when a player enters its area and stops new ones from coming when nobody is left in it. Once
-- flag 105 (group 6 finished) is set, the group no longer comes.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(105) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-06")
end
