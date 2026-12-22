-- matg05.lua
-- When a player is in the area, takes enemy groups 6 and 8 away and starts group 5, unless flag 191 (set when group 5
-- is finished) is on. When nobody is left in the area, no more enemies of group 5 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(191) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05", 1)
end
