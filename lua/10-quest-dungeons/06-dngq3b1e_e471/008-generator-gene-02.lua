-- matg02.lua
-- When a player is in the area, takes enemy group 4 away. If flag 121 is on, it also starts enemy group 2, unless
-- flag 101 shows that this group is already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    if be:FLGisOn(121) == 1 and be:FLGisOn(101) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
end
