-- matg12.lua
-- While a player is in the area, starts enemy group 13 unless flag 223 (set when that group is finished) is on, and
-- takes groups 11 and 18 away. When nobody is left in the area, no more of group 13 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-18")
    if be:FLGisOn(223) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-13", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-13", 1)
end
