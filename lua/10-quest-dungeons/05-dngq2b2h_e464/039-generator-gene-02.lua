-- matg02.lua
-- When a player is in the area, starts enemy group 2, but only after group 1 is finished (flag 120) and while group 2
-- is not (flag 121); after that the area is switched off.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(121) ~= 1 then
        if be:FLGisOn(120) == 1 then
            be:sd("GENERATER", nil, -1, "START", "GENE-02")
        end
    else
        be:MATsetRun(0)
    end
end
