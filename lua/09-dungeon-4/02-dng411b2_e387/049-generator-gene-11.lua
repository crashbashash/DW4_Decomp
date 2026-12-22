-- matg09.lua
-- When a player is in this area, enemy group 11 starts unless already finished (flag 127), and groups 6 and 8 are
-- taken away. When nobody is left in it, group 11 makes no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(127) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-11", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-11", 1)
end
