-- matg01.lua
-- When all players stand in the area, closes door 0 behind its invisible wall, once only, and sets flag 138 (door 0
-- has been shut). It also starts enemy group 1 unless flag 100 shows that the group is already finished.
if be:MATisAllPlayer() == 1 then
    if be:FLGisOn(138) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 0, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall01", 0, "ONHIT")
        be:FLGset(138, 1)
    end
    if be:FLGisOn(100) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    end
end
be:MATsetRun(0)
