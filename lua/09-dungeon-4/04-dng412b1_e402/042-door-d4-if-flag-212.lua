-- matg02.lua
-- Once all players are in the area and flag 212 (set when enemy group 2 is finished) is off, shuts door 0, takes
-- group 1 away and starts group 2. With any player inside, it also takes away groups 4, 5, 7 and 8.
if be:MATisAllPlayer() == 1 and be:FLGisOn(212) ~= 1 then
    if g_door01 ~= 1 then
        be:sd("MODELCTRL", "g_d4door", 0, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall01", 0, "ONHIT")
        g_door01 = 1
    end
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
end
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
end
