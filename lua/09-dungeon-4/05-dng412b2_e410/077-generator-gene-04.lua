-- matg04.lua
-- When a player enters the area, takes enemy groups 7 and 8 away and starts group 4, unless flag 259 (set when group
-- 4 is finished) is on. When the area is left, no more of group 4 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(259) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-04", 1)
end
