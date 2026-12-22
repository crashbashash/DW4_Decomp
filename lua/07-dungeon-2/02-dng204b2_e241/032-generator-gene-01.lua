-- matg01.lua
-- When a player is in the area, takes enemy group 4 away and starts enemy group 1, unless flag 128 shows that group 1
-- was already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    if be:FLGisOn(128) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01", 1)
    end
end
