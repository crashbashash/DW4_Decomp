-- matg08.lua
-- While a player is in its area, takes enemy group 6 away and starts group 8, unless flag 107 (set when group 8 is
-- finished) is on. When nobody is left in the area, group 8 sends no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(107) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-08", 1)
end
