-- matg17.lua
-- When a player is in the area and flag 116 (enemy group 17 finished) is off, closes door 12, puts up its invisible
-- wall and starts enemy group 17.
if be:MATisPlayer() == 1 and be:FLGisOn(116) ~= 1 then
    be:sd("MODELCTRL", "g_d4door", 12, "SQ_SWOF")
    be:sd("HITLANDMODEL", "doorwall13", 0, "ONHIT")
    be:sd("GENERATER", nil, -1, "START", "GENE-17")
end
