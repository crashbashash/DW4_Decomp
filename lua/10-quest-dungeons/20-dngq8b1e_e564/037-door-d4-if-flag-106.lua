-- matg07.lua
-- Any player in the area takes away enemy groups 5, 11 and 14. Unless flag 106 (group 7 finished) is on, group 7
-- starts and door 7 shuts once all players are in; with flag 140 (set by hitting a button) on, one player is enough
-- and the door is not touched.
if be:MATisAllPlayer() == 1 and be:FLGisOn(106) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    if be:FLGisOn(140) ~= 1 and g_door08 ~= 1 then
        be:sd("MODELCTRL", "g_d4door", 7, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall08", 0, "ONHIT")
        g_door08 = 1
    end
end
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-14")
    if be:FLGisOn(140) == 1 and be:FLGisOn(106) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07", 1)
end
