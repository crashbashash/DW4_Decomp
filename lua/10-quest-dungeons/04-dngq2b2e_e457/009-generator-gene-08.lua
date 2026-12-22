-- matg07.lua
-- When a player enters the area, starts enemy group 8 and plays the fire sequence of pharaoh coffin 0, unless flag
-- 127 shows that the group was already finished.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(127) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08")
        be:sd("MODELCTRL", "g_dpharocoffin", 0, "SQ_FIRE")
    end
    be:MATsetRun(0)
end
