-- matg05.lua
-- When a player enters the area, takes enemy group 3 away and starts group 5, unless flag 135 (set when group 5 is
-- finished) is on, so a beaten group does not come again. With nobody left in the area, group 5 makes no more
-- enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    if be:FLGisOn(135) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05", 1)
end
