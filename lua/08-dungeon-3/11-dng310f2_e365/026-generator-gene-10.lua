-- matg10.lua
-- When a player enters the area, takes enemy groups 1 and 8 away and starts group 10, unless flag 140 shows that
-- group 10 was already finished. When nobody is left in the area, no more enemies of group 10 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(140) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10", 1)
end
