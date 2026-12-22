-- matg13.lua
-- Starts enemy group 13 when a player is in its area, unless flag 223 (set when that group is finished) is on; when
-- nobody is left in the area, no more of the group come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(223) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-13")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-13")
end
