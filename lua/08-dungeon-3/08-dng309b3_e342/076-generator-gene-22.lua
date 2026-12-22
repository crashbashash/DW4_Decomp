-- matg22.lua
-- When a player is in the area, takes away enemy groups 8, 10, 12, 13, 20 and 26, and starts group 22 unless flag 178
-- (set when group 22 is finished) is on. When nobody is left in the area, group 22 sends no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-20")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-26")
    if be:FLGisOn(178) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-22", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-22", 1)
end
