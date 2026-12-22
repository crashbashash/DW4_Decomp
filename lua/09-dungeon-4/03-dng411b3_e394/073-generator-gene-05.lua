-- matg05.lua
-- When a player is in the area of enemy group 5, takes away the enemies of group 6 and starts group 5, unless flag
-- 138 (group 5 finished) is set.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(138) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
end
