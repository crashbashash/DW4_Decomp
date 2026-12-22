-- matg10.lua
-- With a player in the area, takes enemy group 6 away and starts group 10, unless flag 109 shows that it is finished.
-- When the area is empty again, group 10 stops sending enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(109) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10", 1)
end
