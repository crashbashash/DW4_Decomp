-- matg13.lua
-- While a player is in the area, takes enemy group 15 away and starts group 13, unless flag 175 (set when group 13 is
-- finished) is on. When nobody is left in the area, group 13 makes no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    if be:FLGisOn(175) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-13", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-13", 1)
end
