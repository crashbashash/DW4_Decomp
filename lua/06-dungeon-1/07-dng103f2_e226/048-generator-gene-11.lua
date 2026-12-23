-- matg10.lua
-- When a player enters this area, starts enemy group 11. Once flag 133 shows that the group was finished (gene11.lua
-- sets it), the area is switched off instead: MATsetRun(0) keeps its script from running again during this stay.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(133) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-11")
    else
        be:MATsetRun(0)
    end
end
