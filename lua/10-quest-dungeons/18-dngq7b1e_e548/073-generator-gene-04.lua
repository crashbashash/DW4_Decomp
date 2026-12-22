-- matg04.lua
-- When a player enters the area, takes enemy groups 2 (with its variant 2V), 3, 5 and 6 away and starts group 4,
-- unless flag 103 (group 4 finished) is set.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02V")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(103) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04", 1)
    end
end
