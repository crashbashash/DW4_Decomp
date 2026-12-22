-- matg06.lua
-- When a player enters the area, takes enemy group 3 away and starts group 6, unless flag 136 (set when group 6 is
-- finished) is on, so a beaten group does not come again. With nobody left in the area, group 6 makes no more
-- enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    if be:FLGisOn(136) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-06", 1)
end
