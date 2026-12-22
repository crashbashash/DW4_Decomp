-- matg06.lua
-- When a player enters or leaves its area and somebody is in it, takes enemy groups 3 and 8 away and starts group 6,
-- unless flag 105 (set when group 6 is finished) is on.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(105) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06", 1)
    end
end
