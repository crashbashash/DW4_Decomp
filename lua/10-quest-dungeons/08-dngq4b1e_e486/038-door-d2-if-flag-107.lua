-- matg08.lua
-- When all players stand in the area, shuts door 12 behind its invisible wall and starts enemy group 8. Does nothing
-- once flag 107 (group 8 finished) is on.
if be:MATisAllPlayer() == 1 and be:FLGisOn(107) ~= 1 then
    be:sd("MODELCTRL", "g_d2door", 12, "SQ_SWOF")
    be:sd("HITLANDMODEL", "doorwall13", 0, "ONHIT")
    be:sd("GENERATER", nil, -1, "START", "GENE-08")
    be:MATsetRun(0)
end
