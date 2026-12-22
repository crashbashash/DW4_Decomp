-- matg05.lua
-- When a player enters the area, takes away enemy groups 6 and 8 and starts group 5, unless flag 191 (set when group
-- 5 is finished) is on. When nobody is left in it, no more of group 5 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(191) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05", 1)
end
