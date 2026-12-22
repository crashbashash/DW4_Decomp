-- matg12.lua
-- When a player is in the area, takes away enemy groups 10, 19 and 22 and starts group 12 unless flag 111 (group 12
-- finished) is on. While flag 120 (group 21 finished) is off, it also sets door 14 open and door 15 closed.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-19")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-22")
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
