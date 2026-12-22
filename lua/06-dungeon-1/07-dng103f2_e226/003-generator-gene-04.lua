-- matg02.lua
-- When a player is in this area, takes away enemy group 6 and starts group 4, unless flag 126 (group 4 finished) is
-- on. When nobody is left in the area, group 4 makes no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(126) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-04", 1)
end
