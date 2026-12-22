-- matg03.lua
-- When a player enters or leaves its area and somebody is in it, takes enemy groups 5 and 6 away and starts group 3,
-- unless flag 102 (set when group 3 is finished) is on.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(102) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03", 1)
    end
end
