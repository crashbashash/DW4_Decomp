-- matg01.lua
-- When a player enters the area, takes away enemy groups 8, 25, 27 and 28 and starts group 1, unless flag 132 (set
-- when group 1 is finished) is on. When nobody is in the area any more, group 1 makes no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-25")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-27")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-28")
    if be:FLGisOn(132) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01", 1)
end
