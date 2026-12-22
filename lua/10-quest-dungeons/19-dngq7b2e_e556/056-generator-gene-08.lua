-- matg08.lua
-- When all players stand in the area, takes enemy group 4 away and starts group 8, unless flag 173 (set when group 8
-- is finished) is on.
if be:MATisAllPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    if be:FLGisOn(173) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08", 1)
    end
end
