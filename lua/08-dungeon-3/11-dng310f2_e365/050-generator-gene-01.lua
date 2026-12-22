-- matg01.lua
-- When a player enters the area, takes enemy groups 3 and 10 away and starts group 1, unless flag 131 shows that
-- group 1 was already finished. When nobody is left in the area, no more enemies of group 1 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    if be:FLGisOn(131) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01", 1)
end
