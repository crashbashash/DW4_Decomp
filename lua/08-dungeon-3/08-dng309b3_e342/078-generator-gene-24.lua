-- matg24.lua
-- When a player enters the area, takes away the living enemies of groups 10, 12, 13, 16 and 21 and starts enemy group
-- 24, unless flag 180 shows that group 24 is already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-16")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-21")
    if be:FLGisOn(180) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-24", 1)
    end
end
