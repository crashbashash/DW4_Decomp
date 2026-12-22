-- matg09.lua
-- Starts enemy group 9 when a player is in the area. Once flag 108 shows that the group is finished, it switches the
-- area's script off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(108) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09")
    else
        be:MATsetRun(0)
    end
end
