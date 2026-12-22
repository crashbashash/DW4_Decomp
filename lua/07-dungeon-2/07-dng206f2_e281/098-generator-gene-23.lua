-- matg23.lua
-- While a player is in this area, takes away enemy groups 8, 14, 18, 20 and 25 and starts group 23, unless flag 154
-- (set when group 23 is finished) is on. When nobody is left in the area, group 23 sends no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-14")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-18")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-20")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-25")
    if be:FLGisOn(154) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-23", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-23", 1)
end
