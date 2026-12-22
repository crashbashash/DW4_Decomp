-- matg03.lua
-- When a player enters or leaves the area: starts enemy group 3 while somebody is in it and stops new enemies when
-- nobody is. Once flag 102 (set when the group is finished) is on, the group is not started again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(102) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-03")
end
