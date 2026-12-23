-- matg12.lua
-- Runs when a player enters or leaves the area of enemy group 12. With somebody inside, it takes away groups 10, 19
-- and 22 and starts group 12, unless flag 111 shows it is beaten. Until group 21 is beaten (flag 120), it also sets
-- door 14 open and door 15 shut; the area of group 19 sets them the other way round.
if be:MATisPlayer() == 1 then
    -- The living enemies of these groups vanish and count as still to come, so their own areas can start them again.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-19")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-22")
    -- Flag 120: group 21 is finished, and doors 14, 15 and 16 stay open. Before that, only one of doors 14 and 15 is
    -- open, by the area entered last.
    if be:FLGisOn(120) ~= 1 then
        be:sd("MODELCTRL", "g_d4door", 14, "SQ_SILENTON")
        be:sd("HITLANDMODEL", "doorwall15", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_d4door", 15, "SQ_SILENTOF")
        be:sd("HITLANDMODEL", "doorwall16", 0, "ONHIT")
    end
    if be:FLGisOn(111) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-12", 1)
    end
end
