-- matg10.lua
-- When a player is in this area, takes enemy group 7 away and starts group 10, unless flag 265 shows that it is
-- already finished. When nobody is left in the area, group 10 makes no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    if be:FLGisOn(265) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10", 1)
end
