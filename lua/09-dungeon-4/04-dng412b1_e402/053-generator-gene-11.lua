-- matg10.lua
-- While a player is in the area, starts enemy group 11 unless flag 221 (set when that group is finished) is on, and
-- takes the living enemies of groups 13 and 15 away.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    if be:FLGisOn(221) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-11", 1)
    end
end
