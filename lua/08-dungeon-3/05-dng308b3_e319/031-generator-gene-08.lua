-- matg08.lua
-- Starts enemy group 8 when a player enters the area and lets no more of it come once nobody is inside. If flag 146
-- shows that the group was already finished, the area is switched off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(146) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-08")
end
