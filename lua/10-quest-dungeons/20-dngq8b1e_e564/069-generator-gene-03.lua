-- matg03.lua
-- When a player enters this area, starts enemy group 3 unless flag 102 shows that it was already beaten. Leaving the
-- area does not stop the group.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(102) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03")
    else
        be:MATsetRun(0)
    end
end
