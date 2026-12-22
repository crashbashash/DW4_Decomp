-- matg10.lua
-- When a player enters the area, takes enemy groups 7 and 14 away and starts group 10 or, once that is finished (flag
-- 153), group 11 until flag 154 is set. When the area is empty, no more of either group come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-14")
    if be:FLGisOn(153) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10", 1)
    elseif be:FLGisOn(154) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-11", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-11", 1)
end
