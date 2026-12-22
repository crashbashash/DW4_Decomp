-- matg06.lua
-- When a player steps into the area, starts enemy group 7 and plays the fire sequence of pharaoh coffin 1, unless the
-- group is already finished (flag 126). The area works only once per visit.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(126) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07")
        be:sd("MODELCTRL", "g_dpharocoffin", 1, "SQ_FIRE")
    end
    be:MATsetRun(0)
end
