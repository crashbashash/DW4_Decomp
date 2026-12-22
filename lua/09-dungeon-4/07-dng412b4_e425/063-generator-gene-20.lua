-- matg20.lua
-- While a player is in the area, takes enemy group 18 away and starts group 20, unless flag 182 (set when group 20 is
-- finished) is on. When nobody is left in the area, group 20 makes no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-18")
    if be:FLGisOn(182) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-20", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-20", 1)
end
