-- matg07.lua
-- When a player enters the area, takes away enemy group 12 and starts group 7, unless flag 122 shows that group 7 was
-- already finished. When a player leaves and nobody is in the area, group 7 makes no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    if be:FLGisOn(122) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07", 1)
end
