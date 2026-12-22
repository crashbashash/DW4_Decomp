-- matg10.lua
-- When a player enters this area, starts enemy group 11. If flag 133 shows that the group was already finished, it
-- calls MATsetRun with 0 for the area instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(133) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-11")
    else
        be:MATsetRun(0)
    end
end
