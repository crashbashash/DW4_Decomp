-- matg06.lua
-- When all players stand in the area, takes enemy group 3 away and starts group 6, unless flag 171 (set when group 6
-- is finished) is on.
if be:MATisAllPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    if be:FLGisOn(171) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06", 1)
    end
end
