-- matg13.lua
-- Once all players are in the area and flag 112 (enemy group 13 finished) is off, closes door 11 with its invisible
-- wall and starts enemy group 13.
if be:MATisAllPlayer() == 1 and be:FLGisOn(112) ~= 1 then
    if g_door12 ~= 1 then
        be:sd("MODELCTRL", "g_d4door", 11, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall12", 0, "ONHIT")
        g_door12 = 1
    end
    be:sd("GENERATER", nil, -1, "START", "GENE-13")
end
