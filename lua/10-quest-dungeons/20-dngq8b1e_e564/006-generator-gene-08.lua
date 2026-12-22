-- matg08.lua
-- When a player is in this area, takes the living enemies of group 10 away and starts enemy group 8, unless flag 107
-- (set when group 8 is finished) is on.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    if be:FLGisOn(107) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08", 1)
    end
end
