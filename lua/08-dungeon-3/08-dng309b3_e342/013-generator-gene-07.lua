-- matg07.lua
-- Starts enemy group 7 when a player is in the area, unless flag 163 shows that the group was already finished; then
-- switches the area off, so that it does this only once.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(163) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07")
    end
    be:MATsetRun(0)
end
