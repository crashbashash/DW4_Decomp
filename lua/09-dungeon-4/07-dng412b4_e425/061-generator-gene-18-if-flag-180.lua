-- matg18.lua
-- While a player is in the area, takes enemy group 20 away and starts group 18, unless flag 180 (set when group 18 is
-- finished) is on. When nobody is left in the area, group 18 makes no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-20")
    if be:FLGisOn(180) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-18", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-18", 1)
end
