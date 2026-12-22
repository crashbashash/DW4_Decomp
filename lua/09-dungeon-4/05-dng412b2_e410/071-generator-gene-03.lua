-- matg03.lua
-- Starts enemy group 3 when a player enters its area, unless flag 258 is on. That flag is set when the group is
-- finished, so it does not come again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(258) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03")
    else
        be:MATsetRun(0)
    end
end
