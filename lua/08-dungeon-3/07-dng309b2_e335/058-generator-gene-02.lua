-- matg03.lua
-- When a player is in the area, takes away the living enemies of groups 5 and 6 and starts enemy group 2, unless flag
-- 128 (set when group 2 is finished) is on.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(128) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
end
