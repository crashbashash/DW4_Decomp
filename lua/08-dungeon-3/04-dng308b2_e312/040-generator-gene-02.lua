-- matg02.lua
-- Starts enemy group 2, whose defeat powers the security gate, when a player enters its area, unless flag 117 (group
-- 2 finished) is set. Takes away groups 4, 6 and 7; with nobody in the area, no more of group 2 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    if be:FLGisOn(117) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02", 1)
end
