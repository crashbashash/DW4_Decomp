-- matg04.lua
-- When a player is in this area, enemy groups 5 and 6 start unless already finished (flags 121 and 122), and groups
-- 2, 8, 11 and 12 are taken away. When nobody is left in it, groups 5 and 6 make no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    if be:FLGisOn(121) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
    if be:FLGisOn(122) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-06", 1)
end
