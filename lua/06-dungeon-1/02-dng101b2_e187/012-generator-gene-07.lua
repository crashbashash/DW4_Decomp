-- matg07.lua
-- When a player is in this area, takes enemy groups 4 and 5 away, their living enemies too, and starts group 7 unless
-- flag 118 shows that it was already beaten. When nobody is left in the area, no more of group 7 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    if be:FLGisOn(118) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07", 1)
end
