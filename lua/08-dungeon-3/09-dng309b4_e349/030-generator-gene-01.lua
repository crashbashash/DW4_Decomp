-- matg01.lua
-- Starts enemy group 1 when a player is in its area, unless flag 211 (set when that group is finished) is on; when
-- nobody is left in the area, no more of the group come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(211) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01")
end
