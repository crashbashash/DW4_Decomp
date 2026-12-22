-- matg11.lua
-- Once all players are in the area, shuts door 7 with its invisible wall and starts enemy group 11, if flag 121 is on
-- and flag 110 (group 11 finished) is off. Also sets flag 138, which keeps door 0 from being shut by its own area.
if be:FLGisOn(121) == 1 and be:MATisAllPlayer() == 1 and be:FLGisOn(110) ~= 1 then
    be:sd("MODELCTRL", "g_d3door", 7, "SQ_SWOF")
    be:sd("HITLANDMODEL", "doorwall08", 0, "ONHIT")
    be:FLGset(138, 1)
    be:sd("GENERATER", nil, -1, "START", "GENE-11")
end
be:MATsetRun(0)
