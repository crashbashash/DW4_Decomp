-- matg06.lua
-- When all players stand in the area, closes door 6 behind them and starts enemy group 6, unless flag 105 (set when
-- that group is finished) is already on.
if be:MATisAllPlayer() == 1 and be:FLGisOn(105) ~= 1 then
    be:sd("MODELCTRL", "g_d2door", 6, "SQ_SWOF")
    be:sd("HITLANDMODEL", "doorwall07", 0, "ONHIT")
    be:sd("GENERATER", nil, -1, "START", "GENE-06")
    be:MATsetRun(0)
end
