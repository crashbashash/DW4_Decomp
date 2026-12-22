-- matg13.lua
-- With a player in the area, takes enemy group 6 away and starts group 13, unless flag 112 shows that it is finished.
-- When the area is empty again, group 13 stops sending enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(112) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-13", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-13", 1)
end
