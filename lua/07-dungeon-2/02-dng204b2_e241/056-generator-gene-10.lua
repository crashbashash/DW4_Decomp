-- matg10.lua
-- When a player enters the area, takes enemy group 5 away and starts group 10, unless flag 137 shows that group 10
-- was already finished. When the area is left, no more enemies of group 10 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    if be:FLGisOn(137) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10", 1)
end
