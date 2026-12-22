-- matg03.lua
-- When a player enters the area, takes enemy groups 1 and 6 away and starts group 3, unless flag 102 (set when group
-- 3 is finished) is on. When nobody is left in the area, no more of group 3 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(102) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-03", 1)
end
