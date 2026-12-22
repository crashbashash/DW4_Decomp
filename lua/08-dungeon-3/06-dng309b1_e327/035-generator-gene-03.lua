-- matg03.lua
-- Starts enemy group 3 when a player is in the area. Once flag 102 shows that the group is finished, it switches the
-- area's script off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(102) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03")
    else
        be:MATsetRun(0)
    end
end
