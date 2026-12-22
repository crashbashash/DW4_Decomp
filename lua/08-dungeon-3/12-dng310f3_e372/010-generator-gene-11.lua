-- matg11.lua
-- When a player enters the area, takes enemy group 6 away and starts group 11, unless flag 159 (set when group 11 is
-- finished) is on. When nobody is left in the area, no more enemies of group 11 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(159) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-11", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-11", 1)
end
