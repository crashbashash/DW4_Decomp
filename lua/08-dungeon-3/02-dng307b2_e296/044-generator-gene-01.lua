-- matg01.lua
-- Starts enemy group 1 when a player is in the area and stops it from making more when nobody is. Once flag 114 shows
-- that the group was finished, the area is switched off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(114) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01")
end
