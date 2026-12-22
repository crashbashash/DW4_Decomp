-- matg18.lua
-- Starts enemy group 18 when a player is in the area. Once flag 174 shows that the group was finished, switches the
-- area off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(174) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-18")
    else
        be:MATsetRun(0)
    end
end
