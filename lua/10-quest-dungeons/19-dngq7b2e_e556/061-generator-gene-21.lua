-- matg14.lua
-- When a player is in the area, takes enemy groups 8 and 11 away and starts group 21, unless flag 186 (set when group
-- 21 is finished) is on. When nobody is left in the area, no more enemies of group 21 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    if be:FLGisOn(186) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-21", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-21", 1)
end
