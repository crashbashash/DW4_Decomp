-- matg17.lua
-- When a player enters the area, takes away enemy groups 13, 15 and 19 and starts group 17, unless flag 203 (set when
-- group 17 is finished) is on. When nobody is left in it, no more of group 17 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-19")
    if be:FLGisOn(203) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-17", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-17", 1)
end
