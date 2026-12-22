-- matg17.lua
-- When a player enters the area, takes away enemy groups 9, 11, 19 and 20 and starts group 17, unless flag 150 (set
-- when group 17 is finished) is on. When nobody is in the area any more, group 17 makes no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-19")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-20")
    if be:FLGisOn(150) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-17", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-17", 1)
end
