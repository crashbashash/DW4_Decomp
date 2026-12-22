-- matg20.lua
-- When a player is in the area, takes enemy group 18 away and starts group 20, unless flag 206 (set when group 20 is
-- finished) is on, so that a beaten group does not come again.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-18")
    if be:FLGisOn(206) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-20", 1)
    end
end
