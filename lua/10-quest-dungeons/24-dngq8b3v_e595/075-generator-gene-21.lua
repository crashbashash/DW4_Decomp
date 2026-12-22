-- matg21.lua
-- When a player is in the area, takes enemy group 19 away and starts group 21, unless flag 207 (set when group 21 is
-- finished) is on, so that a beaten group does not come again.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-19")
    if be:FLGisOn(207) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-21", 1)
    end
end
