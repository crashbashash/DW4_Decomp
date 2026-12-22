-- matg13.lua
-- When a player is in the area, takes enemy groups 8 and 11 away and starts group 20, unless flag 185 (set when group
-- 20 is finished) is on. When nobody is left in the area, no more enemies of group 20 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    if be:FLGisOn(185) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-20", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-20", 1)
end
