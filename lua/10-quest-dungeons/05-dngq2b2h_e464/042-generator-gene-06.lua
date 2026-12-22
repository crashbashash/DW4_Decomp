-- matg05.lua
-- When a player steps into the area, starts enemy group 6 and plays the fire sequence of pharaoh coffin 2, unless the
-- group is already finished (flag 125). The area works only once per visit.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(125) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06")
        be:sd("MODELCTRL", "g_dpharocoffin", 2, "SQ_FIRE")
    end
    be:MATsetRun(0)
end
