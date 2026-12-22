-- matg01.lua
-- Starts enemy group 1 when a player enters its area, unless flag 256 is on. That flag is set when the group is
-- finished, so it does not come again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(256) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
end
