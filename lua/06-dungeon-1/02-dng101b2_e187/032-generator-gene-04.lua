-- matg04.lua
-- When a player enters the area, takes enemy group 7 away and starts group 4, unless flag 115 (set when group 4 is
-- finished) is on. When nobody is left in the area, no more of group 4 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    if be:FLGisOn(115) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-04", 1)
end
