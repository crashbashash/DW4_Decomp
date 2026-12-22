-- matg02.lua
-- When a player is in the area, takes enemy groups 7 and 9 away and starts group 2, unless flag 135 (set when group 2
-- is finished) is on, so a beaten group does not come again. When nobody is in the area, group 2 sends no more
-- enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    if be:FLGisOn(135) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02", 1)
end
