-- matg02.lua
-- When a player enters the area, takes enemy groups 1, 5 and 6 away and starts group 2, unless flag 257 (set when
-- group 2 is finished) is on. When the area is left, no more of group 2 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(257) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02", 1)
end
