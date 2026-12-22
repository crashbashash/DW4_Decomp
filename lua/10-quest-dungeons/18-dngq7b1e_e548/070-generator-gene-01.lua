-- matg01.lua
-- When a player enters the area, takes enemy group 3 away and starts group 1, unless flag 100 (group 1 finished) is
-- set. When nobody is in the area any more, no more enemies of group 1 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    if be:FLGisOn(100) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01", 1)
end
