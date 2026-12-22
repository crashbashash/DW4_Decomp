-- matg08.lua
-- Starts enemy group 9 when a player enters the area, but only on difficulties below 2 and unless flag 108 (group 9
-- finished) is set.
if be:MATisPlayer() == 1 then
    if be:SYSgetDifficulty() < 2 and be:FLGisOn(108) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09")
    end
    be:MATsetRun(0)
end
