-- matg09.lua
-- When a player enters the area, takes away enemy group 7 and starts group 9, unless flag 124 shows that group 9 was
-- already finished. When a player leaves and nobody is in the area, group 9 makes no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    if be:FLGisOn(124) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-09", 1)
end
