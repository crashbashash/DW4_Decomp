-- matg07.lua
-- When all players stand in the area, takes enemy groups 6, 7 and 13 away. While flag 130 (group 9 finished) is off,
-- it also shuts door 6 behind an invisible wall and starts enemy group 9, whose defeat opens the door again.
if be:MATisAllPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
    if be:FLGisOn(130) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 6, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall07", 0, "ONHIT")
        be:sd("GENERATER", nil, -1, "START", "GENE-09", 1)
    end
end
