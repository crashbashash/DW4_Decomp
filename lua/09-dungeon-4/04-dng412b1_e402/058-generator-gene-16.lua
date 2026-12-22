-- matg15.lua
-- While a player is in the area, starts enemy group 16 unless flag 226 (set when that group is finished) is on, and
-- takes group 12 away. When nobody is left in the area, no more of group 16 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    if be:FLGisOn(226) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-16", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-16", 1)
end
