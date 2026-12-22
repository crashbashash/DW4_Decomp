-- matg04.lua
-- When a player enters or leaves this area while somebody is in it, starts enemy group 4, as long as flag 103 (set
-- when that group is finished) is off. Once the flag is on, it switches the area's script off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(103) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04")
    else
        be:MATsetRun(0)
    end
end
