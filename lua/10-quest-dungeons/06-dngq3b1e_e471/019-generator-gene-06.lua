-- matg06.lua
-- When a player is in the area, takes enemy group 8 away. Unless flag 105 shows that group 6 is already finished, it
-- also takes group 13 away and starts group 6.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(105) ~= 1 then
        be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
        be:sd("GENERATER", nil, -1, "START", "GENE-06", 1)
    end
end
