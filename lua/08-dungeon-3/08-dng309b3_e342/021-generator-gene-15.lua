-- matg15.lua
-- Starts enemy group 15 when a player is in the area. Once flag 171 shows that the group was finished, switches the
-- area off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(171) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-15")
    else
        be:MATsetRun(0)
    end
end
