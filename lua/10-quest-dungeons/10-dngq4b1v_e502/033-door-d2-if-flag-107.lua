-- matg08.lua
-- When all players stand in the area and flag 107 (set when enemy group 8 is finished) is off, shuts door 12 behind
-- them and starts enemy group 8. The area then stops running.
if be:MATisAllPlayer() == 1 and be:FLGisOn(107) ~= 1 then
    be:sd("MODELCTRL", "g_d2door", 12, "SQ_SWOF")
    be:sd("HITLANDMODEL", "doorwall13", 0, "ONHIT")
    be:sd("GENERATER", nil, -1, "START", "GENE-08")
    be:MATsetRun(0)
end
