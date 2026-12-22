-- matg02.lua
-- Starts enemy group 1 when a player enters the second of its two areas, unless flag 127 (set when the group is
-- finished) is on. When nobody is left in either area, no more of its enemies come.
if be:MATisPlayer() == 1 then
    g_pcOnMatG02 = 1
    if be:FLGisOn(127) == 0 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
else
    g_pcOnMatG02 = 0
    if g_pcOnMatG01 ~= 1 then
        be:sd("GENERATER", nil, -1, "STOP", "GENE-01")
    end
end
