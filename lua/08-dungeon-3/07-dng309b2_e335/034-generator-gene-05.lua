-- matg06.lua
-- While a player is in the area, takes enemy groups 8, 9 and 12 away and starts group 5, unless flag 131 (group 5
-- finished) is set. When nobody is left in it, group 5 stops sending enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    if be:FLGisOn(131) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05", 1)
end
