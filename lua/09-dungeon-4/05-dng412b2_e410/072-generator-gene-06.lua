-- matg06.lua
-- Starts enemy group 6 when a player enters its area, unless flag 261 is on. That flag is set when the group is
-- finished, so it does not come again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(261) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06")
    else
        be:MATsetRun(0)
    end
end
