-- matg18.lua
-- When a player enters the area, takes away enemy groups 13, 15 and 21 and starts group 18, unless flag 151 (set when
-- group 18 is finished) is on. When nobody is in the area any more, group 18 makes no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-21")
    if be:FLGisOn(151) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-18", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-18", 1)
end
