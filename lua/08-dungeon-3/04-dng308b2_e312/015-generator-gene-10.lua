-- matg10.lua
-- When a player enters the area, starts enemy group 10 as long as flag 125 is off, that is, until the group has been
-- finished once. If the flag is on, it calls MATsetRun(0) for the area instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(125) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10")
    else
        be:MATsetRun(0)
    end
end
