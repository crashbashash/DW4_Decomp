-- matg05.lua
-- When a player enters the area, takes enemy group 2 away and starts group 5, unless flag 260 (set when group 5 is
-- finished) is on. When the area is left, no more of group 5 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    if be:FLGisOn(260) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05", 1)
end
