-- matg19.lua
-- While a player is in the area, takes enemy group 17 away and starts group 19, unless flag 181 (set when group 19 is
-- finished) is on. When nobody is left in the area, group 19 makes no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-17")
    if be:FLGisOn(181) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-19", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-19", 1)
end
