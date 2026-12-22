-- matg02.lua
-- When a player enters this area, starts enemy group 2 unless flag 101 shows that it was already beaten; when the
-- area is left, the group makes no more enemies.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(101) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02")
end
