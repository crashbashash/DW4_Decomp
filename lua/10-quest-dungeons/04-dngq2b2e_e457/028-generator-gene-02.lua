-- matg02.lua
-- When a player enters the area, starts enemy group 2 if group 1 is finished (flag 120) and group 2 is not yet (flag
-- 121 off).
if be:MATisPlayer() == 1 then
    if be:FLGisOn(121) ~= 1 then
        if be:FLGisOn(120) == 1 then
            be:sd("GENERATER", nil, -1, "START", "GENE-02")
        end
    else
        be:MATsetRun(0)
    end
end
