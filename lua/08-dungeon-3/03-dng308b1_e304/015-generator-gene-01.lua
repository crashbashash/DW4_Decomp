-- matg01.lua
-- Starts enemy group 1 when a player is in its area, as long as flag 100 (set when the group is finished) is off;
-- after that it switches the area off.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(100) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
end
