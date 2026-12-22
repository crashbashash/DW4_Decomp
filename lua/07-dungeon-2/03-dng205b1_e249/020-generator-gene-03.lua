-- matg03.lua
-- When a player is in the area, takes away enemy groups 1, 4, 6, 7 and 9 and starts group 3, unless flag 102 (set
-- when group 3 is finished) is on. Leaving the area does not stop group 3.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    if be:FLGisOn(102) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03", 1)
    end
end
