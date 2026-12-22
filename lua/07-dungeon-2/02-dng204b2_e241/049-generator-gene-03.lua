-- matg03.lua
-- When a player is in the area, takes enemy group 5 away and starts enemy group 3, unless flag 130 shows that group 3
-- was already finished.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    if be:FLGisOn(130) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03", 1)
    end
end
