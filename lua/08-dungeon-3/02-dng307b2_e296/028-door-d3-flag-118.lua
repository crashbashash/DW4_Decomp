-- gene05.lua
-- When enemy group 5 is finished, opens doors 2 and 3 with their invisible walls and sets flag 118, so that the group
-- does not come again. If flag 137 is still off, g_dcap object 1 also plays its damage sequence.
be:sd("MODELCTRL", "g_d3door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d3door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(118, 1)
if be:FLGisOn(137) == 0 then
    be:sd("MODELCTRL", "g_dcap", 1, "SQ_DDMG", 30)
end
