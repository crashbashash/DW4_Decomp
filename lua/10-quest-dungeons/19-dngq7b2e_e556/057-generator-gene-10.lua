-- matg10.lua
-- When a player is in the area, takes enemy groups 4 and 8 away and starts group 10, unless flag 175 (set when group
-- 10 is finished) is on. When nobody is left in the area, no more enemies of group 10 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(175) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10", 1)
end
