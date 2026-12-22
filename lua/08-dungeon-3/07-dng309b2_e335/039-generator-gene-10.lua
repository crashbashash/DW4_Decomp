-- matg11.lua
-- While a player is in the area, takes enemy groups 6, 8 and 17 away and starts group 10, unless flag 136 (group 10
-- finished) is set. When nobody is left in it, group 10 stops sending enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-17")
    if be:FLGisOn(136) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10", 1)
end
