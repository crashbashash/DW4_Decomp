-- matg09.lua
-- When a player is in the area and flag 108 (enemy group 9 finished) is off, closes door 9, puts up its invisible
-- wall and starts enemy group 9.
if be:MATisPlayer() == 1 and be:FLGisOn(108) ~= 1 then
    be:sd("MODELCTRL", "g_d4door", 9, "SQ_SWOF")
    be:sd("HITLANDMODEL", "doorwall10", 0, "ONHIT")
    be:sd("GENERATER", nil, -1, "START", "GENE-09")
end
