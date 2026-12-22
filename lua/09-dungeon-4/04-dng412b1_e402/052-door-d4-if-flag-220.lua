-- matg09.lua
-- Once all players are in the area and flag 220 (set when enemy group 10 is finished) is off, shuts door 7 and starts
-- group 10. With any player inside, it also takes away groups 5 to 8, 13 and 15 to 17.
if be:MATisAllPlayer() == 1 and be:FLGisOn(220) ~= 1 then
    if g_door08 ~= 1 then
        be:sd("MODELCTRL", "g_d4door", 7, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall08", 0, "ONHIT")
        g_door08 = 1
    end
    be:sd("GENERATER", nil, -1, "START", "GENE-10", 1)
end
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-16")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-17")
end
