-- matg02.lua
-- When a player is in the area, takes enemy group 4 away and starts enemy group 2, unless flag 129 shows that group 2
-- was already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    if be:FLGisOn(129) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
end
