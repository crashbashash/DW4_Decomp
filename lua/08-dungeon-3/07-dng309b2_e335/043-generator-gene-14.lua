-- matg15.lua
-- When a player is in the area, takes enemy groups 7, 11 and 12 away and starts group 14, unless flag 140 (group 14
-- finished) is set.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    if be:FLGisOn(140) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-14", 1)
    end
end
