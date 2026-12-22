-- matg06.lua
-- When a player is in this area, takes enemy groups 4 and 15 away and starts group 6, unless flag 105 (set when group
-- 6 is finished) is on. When nobody is left in it, no more enemies of group 6 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    if be:FLGisOn(105) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-06", 1)
end
