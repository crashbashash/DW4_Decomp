-- matg01.lua
-- When a player enters the area, starts enemy group 1 unless flag 100 is on, which is set when that group is
-- finished; in that case the area is switched off.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(100) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
end
