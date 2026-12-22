-- matg06.lua
-- When a player enters the area, takes enemy group 3 away and starts group 6, unless flag 117 (set when group 6 is
-- finished) is on. When nobody is left in the area, no more of group 6 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    if be:FLGisOn(117) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-06", 1)
end
