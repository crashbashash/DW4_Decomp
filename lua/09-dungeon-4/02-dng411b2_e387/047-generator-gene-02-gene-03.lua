-- matg02.lua
-- When a player is in this area, enemy groups 2 and 3 start unless already finished (flags 118 and 119), and groups 5
-- and 6 are taken away. When nobody is left in it, groups 2 and 3 make no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(118) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
    if be:FLGisOn(119) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-03", 1)
end
