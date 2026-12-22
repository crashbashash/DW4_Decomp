-- matg05.lua
-- When a player enters the area, plays the fire sequence of pharaoh coffin 2 and starts enemy group 5, unless flag
-- 124 (set when that group is finished) is on. The area then switches itself off.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(124) ~= 1 then
        be:sd("MODELCTRL", "g_dpharocoffin", 2, "SQ_FIRE")
        be:sd("GENERATER", nil, -1, "START", "GENE-05")
    end
    be:MATsetRun(0)
end
