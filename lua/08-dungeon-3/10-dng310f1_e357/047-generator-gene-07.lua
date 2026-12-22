-- matg07.lua
-- Starts enemy group 7 when a player enters its area and stops new ones from coming when nobody is left in it. Once
-- flag 106 (group 7 finished) is set, the group no longer comes.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(106) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07")
end
