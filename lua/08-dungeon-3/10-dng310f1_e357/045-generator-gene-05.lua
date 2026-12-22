-- matg05.lua
-- Starts enemy group 5 when a player enters its area and stops new ones from coming when nobody is left in it. Once
-- flag 104 (group 5 finished) is set, the group no longer comes.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(104) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05")
end
