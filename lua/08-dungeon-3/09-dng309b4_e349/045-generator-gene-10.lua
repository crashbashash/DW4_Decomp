-- matg10.lua
-- Starts enemy group 10 when a player is in its area, unless flag 220 (set when that group is finished) is on.
-- Leaving the area does not stop the group.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(220) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10")
    else
        be:MATsetRun(0)
    end
end
