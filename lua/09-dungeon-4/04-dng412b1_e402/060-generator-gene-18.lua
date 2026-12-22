-- matg17.lua
-- While a player is in the area, starts enemy group 18 unless flag 228 (set when that group is finished) is on, and
-- takes the living enemies of groups 15 and 16 away.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-16")
    if be:FLGisOn(228) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-18", 1)
    end
end
