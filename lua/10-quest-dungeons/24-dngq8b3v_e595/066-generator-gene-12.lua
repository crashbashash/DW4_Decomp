-- matg12.lua
-- When a player is in the area, takes enemy group 15 away and starts group 12, unless flag 198 (set when group 12 is
-- finished) is on. When nobody is left in the area, no more enemies of group 12 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    if be:FLGisOn(198) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-12", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-12", 1)
end
