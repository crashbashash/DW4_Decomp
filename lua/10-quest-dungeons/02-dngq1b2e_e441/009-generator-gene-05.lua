-- matg05.lua
-- When a player enters the area, takes away enemy groups 2 and 3 and starts group 5, unless flag 114 shows that group
-- 5 was already beaten. When nobody is left there, no more of group 5 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    if be:FLGisOn(114) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05", 1)
end
