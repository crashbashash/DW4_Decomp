-- matg17.lua
-- Starts enemy group 17 when a player steps into the area. If flag 155 shows that the group was already finished, the
-- area is switched off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(155) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-17")
    else
        be:MATsetRun(0)
    end
end
