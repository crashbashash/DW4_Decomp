-- matg19.lua
-- Runs when a player enters or leaves the area of enemy group 19. With somebody inside, it takes away groups 12, 15,
-- 22 and 23 and starts group 19, unless flag 118 shows it is beaten. Until group 21 is beaten (flag 120), it also
-- sets door 14 shut and door 15 open; the area of group 12 sets them the other way round.
if be:MATisPlayer() == 1 then
    -- The living enemies of these groups vanish and count as still to come, so their own areas can start them again.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-22")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-23")
    -- Flag 120: group 21 is finished, and doors 14, 15 and 16 stay open. Before that, only one of doors 14 and 15 is
    -- open, by the area entered last.
    if be:FLGisOn(120) ~= 1 then
        be:sd("MODELCTRL", "g_d4door", 14, "SQ_SILENTOF")
        be:sd("HITLANDMODEL", "doorwall15", 0, "ONHIT")
        be:sd("MODELCTRL", "g_d4door", 15, "SQ_SILENTON")
        be:sd("HITLANDMODEL", "doorwall16", 0, "OFFHIT")
    end
    if be:FLGisOn(118) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-19", 1)
    end
end
