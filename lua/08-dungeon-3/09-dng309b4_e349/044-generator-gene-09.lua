-- matg09.lua
-- Starts enemy group 9 when a player is in its area, unless flag 219 (set when that group is finished) is on. Leaving
-- the area does not stop the group.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(219) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09")
    else
        be:MATsetRun(0)
    end
end
