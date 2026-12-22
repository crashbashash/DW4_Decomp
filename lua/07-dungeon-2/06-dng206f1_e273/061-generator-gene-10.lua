-- matg10.lua
-- When a player enters the area, takes enemy group 1 away and starts group 10, unless flag 109 (set when group 10 is
-- finished) is on. When nobody is left there, no more enemies of group 10 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    if be:FLGisOn(109) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10", 1)
end
