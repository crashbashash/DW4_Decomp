-- matg03.lua
-- When a player enters the area, plays the fire sequence of pharaoh coffin 0 and starts enemy group 3, unless flag
-- 122 (set when that group is finished) is on. The area then switches itself off.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(122) ~= 1 then
        be:sd("MODELCTRL", "g_dpharocoffin", 0, "SQ_FIRE")
        be:sd("GENERATER", nil, -1, "START", "GENE-03")
    end
    be:MATsetRun(0)
end
