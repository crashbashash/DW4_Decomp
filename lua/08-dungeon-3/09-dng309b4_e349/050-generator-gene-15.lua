-- matg15.lua
-- When a player is in the area, takes away the enemies of groups 3, 5 and 23 and starts group 15, unless flag 225
-- (set when group 15 is finished) is on.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-23")
    if be:FLGisOn(225) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-15", 1)
    end
end
