-- matg04.lua
-- Starts enemy group 4 when a player is in the area. Once flag 103 shows that the group is finished, it switches the
-- area's script off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(103) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04")
    else
        be:MATsetRun(0)
    end
end
