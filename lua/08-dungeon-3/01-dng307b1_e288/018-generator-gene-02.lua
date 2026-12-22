-- matg02.lua
-- Runs when a player enters or leaves an area: with somebody inside, starts enemy group 2 as long as flag 101 (set
-- when that group is finished) is off; otherwise it switches the area's script off.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(101) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02")
    else
        be:MATsetRun(0)
    end
end
