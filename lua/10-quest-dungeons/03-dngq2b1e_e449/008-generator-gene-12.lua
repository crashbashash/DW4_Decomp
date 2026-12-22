-- matg11.lua
-- When a player enters the area, starts enemy group 12 and plays the fire sequence of the pharaoh's coffin, unless
-- flag 111 shows that the group is already finished. Works only once per visit, and not at all on the lowest
-- difficulty.
if be:SYSgetDifficulty() < 1 then
    be:MATsetRun(0)
    return
end
if be:MATisPlayer() == 1 then
    if be:FLGisOn(111) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-12")
        be:sd("MODELCTRL", "g_dpharocoffin", 0, "SQ_FIRE")
    end
    be:MATsetRun(0)
end
