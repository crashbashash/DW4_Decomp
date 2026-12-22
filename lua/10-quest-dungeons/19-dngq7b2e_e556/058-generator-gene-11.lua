-- matg11.lua
-- When a player is in the area, takes enemy group 8 away and starts group 11, unless flag 176 (set when group 11 is
-- finished) is on.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(176) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-11", 1)
    end
end
