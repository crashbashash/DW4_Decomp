-- matg05.lua
-- When a player is in the area, takes enemy group 3 away and starts group 5, unless flag 116 (set when group 5 is
-- finished) is on. Leaving the area does not stop group 5.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    if be:FLGisOn(116) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
end
