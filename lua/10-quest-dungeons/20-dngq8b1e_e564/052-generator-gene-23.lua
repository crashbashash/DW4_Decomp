-- matg23.lua
-- When a player enters this area, takes away enemy groups 18 and 19 and starts group 23 unless flag 122 shows that it
-- was already beaten; when the area is left, group 23 makes no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-18")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-19")
    if be:FLGisOn(122) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-23", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-23", 1)
end
