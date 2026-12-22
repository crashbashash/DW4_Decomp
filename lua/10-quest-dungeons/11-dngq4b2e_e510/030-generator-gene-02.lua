-- matg02.lua
-- When a player is in the area, takes enemy group 6 away and starts group 2, unless flag 121 (set when group 2 is
-- finished) is on. With nobody in the area, group 2 sends no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(121) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02", 1)
end
