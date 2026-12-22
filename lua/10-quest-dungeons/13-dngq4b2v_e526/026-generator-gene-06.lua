-- matg06.lua
-- While a player is in the area, takes enemy groups 9 and 10 away and starts group 6, unless flag 125 (group 6
-- finished) or flag 137 (tower g_d2dktower destroyed) is on. Stops group 6 when nobody is left in the area.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    if be:FLGisOn(125) ~= 1 and be:FLGisOn(137) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-06", 1)
end
