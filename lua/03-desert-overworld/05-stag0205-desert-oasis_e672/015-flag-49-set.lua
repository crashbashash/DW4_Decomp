-- brk_g_eneplugz02.lua
-- Runs each time an energy plug breaks and counts it; at the 36th, the last one, switches the energy generator on and
-- sets flag 49, so that it is already on at the next visit.
g_eneplug = g_eneplug + 1
if be:FLGisOn(49) == 0 and g_eneplug == 36 then
    be:sd("MODELCTRL", "g_enegeneratorz02", 0, "SQ_SWON")
    be:FLGset(49, 1)
end
