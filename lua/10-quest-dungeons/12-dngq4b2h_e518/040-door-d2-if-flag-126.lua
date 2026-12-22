-- matg07.lua
-- When all players stand in the area, closes door 1 behind an invisible wall and starts enemy group 7. Once flag 126
-- (set when group 7 is finished) is on, it only switches the area off.
if be:MATisAllPlayer() == 1 then
    if be:FLGisOn(126) ~= 1 then
        be:sd("MODELCTRL", "g_d2door", 1, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall02", 0, "ONHIT")
        be:sd("GENERATER", nil, -1, "START", "GENE-07")
    else
        be:MATsetRun(0)
    end
end
