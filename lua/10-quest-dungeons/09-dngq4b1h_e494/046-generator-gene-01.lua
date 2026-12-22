-- matg01.lua
-- When a player enters or leaves the area: starts enemy group 1 while somebody is in it and stops new enemies when
-- nobody is. Once flag 100 (set when the group is finished) is on, the group is not started again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(100) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01")
end
