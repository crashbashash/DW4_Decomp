-- matg02.lua
-- Starts enemy group 2 when a player is in its area, unless flag 188 (set when the group is finished) is on; when
-- nobody is in the area any more, no more of its enemies come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(188) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02")
    end
    be:MATsetRun(0)
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02")
end
