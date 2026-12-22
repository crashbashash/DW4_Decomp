-- matg11.lua
-- While a player is in the area, starts enemy group 12 unless flag 222 (set when that group is finished) is on, and
-- takes groups 16 and 17 away. When nobody is left in the area, no more of group 12 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-16")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-17")
    if be:FLGisOn(222) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-12", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-12", 1)
end
