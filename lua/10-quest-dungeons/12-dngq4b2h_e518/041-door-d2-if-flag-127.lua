-- matg08.lua
-- When a player is in the area, takes enemy groups 3, 4 and 5 away, the living ones too. While flag 127 (set when
-- group 8 is finished) is off, it also closes doors 3 and 4 and starts enemy group 8.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    if be:FLGisOn(127) ~= 1 then
        be:sd("MODELCTRL", "g_d2door", 3, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall04", 0, "ONHIT")
        be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall05", 0, "ONHIT")
        be:sd("GENERATER", nil, -1, "START", "GENE-08", 1)
    end
end
