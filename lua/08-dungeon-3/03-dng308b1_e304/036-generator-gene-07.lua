-- matg07.lua
-- When a player enters or leaves its area and somebody is in it, takes enemy groups 4 and 5 away and starts group 7,
-- unless flag 106 (set when group 7 is finished) is on.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    if be:FLGisOn(106) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
end
