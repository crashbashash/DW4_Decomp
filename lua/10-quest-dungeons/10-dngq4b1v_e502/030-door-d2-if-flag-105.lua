-- matg06.lua
-- When all players stand in the area and flag 105 (group 6 finished) is not set, closes door 6 behind its invisible
-- wall and starts enemy group 6, locking the players in for the fight.
if be:MATisAllPlayer() == 1 and be:FLGisOn(105) ~= 1 then
    be:sd("MODELCTRL", "g_d2door", 6, "SQ_SWOF")
    be:sd("HITLANDMODEL", "doorwall07", 0, "ONHIT")
    be:sd("GENERATER", nil, -1, "START", "GENE-06")
    be:MATsetRun(0)
end
