-- matg03.lua
-- When a player is in the area, takes enemy groups 5 and 6 away and starts group 3, unless flag 114 (set when group 3
-- is finished) is on. Leaving the area does not stop group 3.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(114) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03", 1)
    end
end
