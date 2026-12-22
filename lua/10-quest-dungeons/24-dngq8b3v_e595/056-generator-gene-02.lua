-- matg02.lua
-- When a player is in the area, starts enemy group 2, as long as flag 188 (set when that group is finished) is off.
-- When nobody is left in the area, no more enemies of the group come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(188) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02")
    end
    be:MATsetRun(0)
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02")
end
