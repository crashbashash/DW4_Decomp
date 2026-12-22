-- matg07.lua
-- When all players stand in the area, takes enemy group 3 away and starts group 7, unless flag 172 (set when group 7
-- is finished) is on.
if be:MATisAllPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    if be:FLGisOn(172) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
end
