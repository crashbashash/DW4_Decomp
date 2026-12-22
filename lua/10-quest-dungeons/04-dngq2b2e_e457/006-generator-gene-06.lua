-- matg05.lua
-- When a player enters the area, starts enemy group 6 and plays the fire sequence of pharaoh coffin 2, unless flag
-- 125 shows that the group was already finished.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(125) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06")
        be:sd("MODELCTRL", "g_dpharocoffin", 2, "SQ_FIRE")
    end
    be:MATsetRun(0)
end
