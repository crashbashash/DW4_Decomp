-- matg06.lua
-- Starts enemy group 6 when a player is in the area, unless flag 162 shows that the group was already finished; then
-- switches the area off, so that it does this only once.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(162) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06")
    end
    be:MATsetRun(0)
end
