-- matg03.lua
-- Starts enemy group 3 when a player is in its area, unless flag 213 (set when that group is finished) is on; when
-- nobody is left in the area, no more of the group come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(213) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-03")
end
