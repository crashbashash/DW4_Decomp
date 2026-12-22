-- matg02.lua
-- When a player enters or leaves this area and somebody is in it, starts enemy group 2, unless flag 145 is on. That
-- flag is set when group 2 is finished, so the group does not come again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(145) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02")
    else
        be:MATsetRun(0)
    end
end
