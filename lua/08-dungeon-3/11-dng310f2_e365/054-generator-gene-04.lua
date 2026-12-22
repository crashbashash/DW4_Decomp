-- matg04.lua
-- When a player enters the area, takes enemy group 2 away and starts group 4, unless flag 134 (set when group 4 is
-- finished) is on, so a beaten group does not come again. With nobody left in the area, group 4 makes no more
-- enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    if be:FLGisOn(134) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-04", 1)
end
