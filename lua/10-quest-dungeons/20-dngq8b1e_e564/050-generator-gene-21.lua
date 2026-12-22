-- matg21.lua
-- When a player is in the area, takes away enemy groups 11, 18, 20 and 23 and starts group 21, unless flag 120 shows
-- that it is finished. When nobody is left in the area, no more enemies of group 21 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-18")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-20")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-23")
    if be:FLGisOn(120) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-21", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-21", 1)
end
